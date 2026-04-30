#include <hoss/Keyvalues.hpp>

#include <fstream>
#include <spdlog/spdlog.h>
#include <sstream>

namespace hoss::kv {
namespace {
enum class TokenType {
  String,
  BlockOpen,
  BlockClose,
  EndOfFile,
};

struct Token {
  Token(TokenType type, std::string value, int line)
      : type(type), value(std::move(value)), line(line) {}
  TokenType type;
  std::string value;
  int line = 1;
};

class Lexer {
public:
  explicit Lexer(std::string_view source) : m_source(source) {}

  [[nodiscard]] std::expected<Token, ParseError> Next() {
    SkipWhitespaceAndComments();

    if (IsEof())
      return Token{TokenType::EndOfFile, {}, m_line};

    const char c = Peek();

    if (c == '{') {
      Advance();
      return Token{TokenType::BlockOpen, "{", m_line};
    }

    if (c == '}') {
      Advance();
      return Token{TokenType::BlockClose, "}", m_line};
    }

    if (c == '"')
      return ReadQuotedString();

    return ReadUnquotedString();
  }

  [[nodiscard]] int Line() const noexcept { return m_line; }

private:
  std::string_view m_source;
  size_t m_pos{};
  int m_line{};

  [[nodiscard]] bool IsEof() const noexcept { return m_pos >= m_source.size(); }

  [[nodiscard]] char Peek() const noexcept {
    return IsEof() ? '\0' : m_source[m_pos];
  }

  char Advance() noexcept {
    const char c = m_source[m_pos++];
    if (c == '\n')
      ++m_line;
    return c;
  }

  void SkipWhitespaceAndComments() {
    while (!IsEof()) {
      const char c = Peek();

      if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
        Advance();
        continue;
      }

      if (c == '/' && m_pos + 1 < m_source.size() &&
          m_source[m_pos + 1] == '/') {
        while (!IsEof() && Peek() != '\n')
          Advance();
        continue;
      }

      break;
    }
  }

  [[nodiscard]] std::expected<Token, ParseError> ReadQuotedString() {
    const int start_line = m_line;
    Advance();

    std::string result;
    result.reserve(64);

    while (!IsEof()) {
      const char c = Advance();

      if (c == '"')
        return Token{TokenType::String, std::move(result), start_line};

      if (c == '\n')
        return std::unexpected(
            ParseError{"Unterminated string literal", start_line});

      if (c == '\\' && !IsEof()) {
        const char next = Advance();
        switch (next) {
        case '"':
          result += '"';
          break;
        case '\\':
          result += '\\';
          break;
        case 'n':
          result += '\n';
          break;
        case 't':
          result += '\t';
          break;
        default:
          result += next;
          break;
        }
        continue;
      }

      result += c;
    }

    return std::unexpected(
        ParseError{"Unterminated string literal", start_line});
  }

  [[nodiscard]] std::expected<Token, ParseError> ReadUnquotedString() {
    const int start_line = m_line;
    std::string result;
    result.reserve(32);

    while (!IsEof()) {
      const char c = Peek();

      if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '{' ||
          c == '}')
        break;

      if (c == '/' && m_pos + 1 < m_source.size() && m_source[m_pos + 1] == '/')
        break;

      result += Advance();
    }

    if (result.empty())
      return std::unexpected(ParseError{"Unexpected character", m_line});

    return Token{TokenType::String, std::move(result), start_line};
  }
};

class Parser {
public:
  explicit Parser(std::string_view source)
      : m_lexer(source), m_current({TokenType::EndOfFile, "", 0}) {}

  [[nodiscard]] std::expected<KvDocument, ParseError> ParseDocument() {
    KvDocument doc;

    auto tok = m_lexer.Next();
    if (!tok)
      return std::unexpected(tok.error());
    m_current = std::move(*tok);

    while (m_current.type != TokenType::EndOfFile) {
      if (m_current.type != TokenType::String) {
        return std::unexpected(
            ParseError{"Expected block name, got '" + m_current.value + "'",
                       m_current.line});
      }

      auto node = ParseBlock();
      if (!node)
        return std::unexpected(node.error());
      doc.roots.push_back(std::move(*node));
    }

    return doc;
  }

private:
  Lexer m_lexer;
  Token m_current;

  [[nodiscard]] std::expected<void, ParseError> Consume() {
    auto tok = m_lexer.Next();
    if (!tok)
      return std::unexpected(tok.error());
    m_current = std::move(*tok);
    return {};
  }

  [[nodiscard]] std::expected<KvNode, ParseError> ParseBlock() {
    KvNode node;
    node.key = std::move(m_current.value);
    const int key_line = m_current.line;

    if (auto r = Consume(); !r)
      return std::unexpected(r.error());

    if (m_current.type != TokenType::BlockOpen) {
      return std::unexpected(ParseError{
          "Expected '{' after block name '" + node.key + "'", key_line});
    }

    if (auto r = Consume(); !r)
      return std::unexpected(r.error());

    while (m_current.type != TokenType::BlockClose) {
      if (m_current.type == TokenType::EndOfFile) {
        return std::unexpected(
            ParseError{"Unexpected end of file — missing '}'", m_current.line});
      }

      if (m_current.type != TokenType::String) {
        return std::unexpected(ParseError{
            "Expected key, got '" + m_current.value + "'", m_current.line});
      }

      auto child = ParseChild();
      if (!child)
        return std::unexpected(child.error());
      node.children.push_back(std::move(*child));
    }

    if (auto r = Consume(); !r)
      return std::unexpected(r.error());

    return node;
  }

  [[nodiscard]] std::expected<KvNode, ParseError> ParseChild() {
    std::string key = std::move(m_current.value);
    const int key_line = m_current.line;

    if (auto r = Consume(); !r)
      return std::unexpected(r.error());

    if (m_current.type == TokenType::BlockOpen) {
      m_current.value = std::move(key);
      m_current.line = key_line;
      m_current.type = TokenType::String;
      return ParseBlock();
    }

    if (m_current.type == TokenType::String) {
      KvNode node;
      node.key = std::move(key);
      node.value = std::move(m_current.value);

      if (auto r = Consume(); !r)
        return std::unexpected(r.error());
      return node;
    }

    return std::unexpected(
        ParseError{"Expected value or '{' after key '" + key + "'", key_line});
  }
};
} // namespace

std::expected<KvDocument, ParseError> Parse(std::string_view source) {
  Parser parser(source);
  return parser.ParseDocument();
}

std::expected<KvDocument, ParseError> ParseFile(std::string_view path) {
  std::ifstream file(path.data(), std::ios::binary);

  if (!file.is_open()) {
    return std::unexpected(
        ParseError{"Could not open file: " + std::string(path), 0});
  }

  std::ostringstream ss;
  ss << file.rdbuf();
  const std::string source = ss.str();

  auto result = Parse(source);

  if (!result)
    spdlog::error("KV: {}", result.error().Format());

  return result;
}

} // namespace hoss::kv
