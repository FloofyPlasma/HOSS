#ifndef HOSS_KEYVALUES_HPP
#define HOSS_KEYVALUES_HPP

#include <expected>
#include <format>
#include <string>
#include <string_view>
#include <vector>

namespace hoss::kv {

struct KvNode {
  std::string key;
  std::string value;
  std::vector<KvNode> children;

  [[nodiscard]] bool IsBlock() const {
    return !children.empty() || (value.empty() && key != "");
  }
  [[nodiscard]] bool IsLeaf() const { return !IsBlock(); }

  [[nodiscard]] std::string_view Get(std::string_view k,
                                     std::string_view default_val = "") const {
    for (const auto& child : children)
      if (child.key == k)
        return child.value;
    return default_val;
  }

  [[nodiscard]] std::vector<const KvNode*> GetAll(std::string_view k) const {
    std::vector<const KvNode*> result;
    for (const auto& child : children)
      if (child.key == k)
        result.push_back(&child);
    return result;
  }

  [[nodiscard]] const KvNode* GetBlock(std::string_view k) const {
    for (const auto& child : children)
      if (child.key == k && !child.children.empty())
        return &child;
    return nullptr;
  }

  [[nodiscard]] std::vector<const KvNode*> GetBlocks(std::string_view k) const {
    std::vector<const KvNode*> result;
    for (const auto& child : children)
      if (child.key == k && !child.children.empty())
        result.push_back(&child);
    return result;
  }

  [[nodiscard]] bool Has(std::string_view k) const {
    for (const auto& child : children)
      if (child.key == k)
        return true;
    return false;
  }
};

struct KvDocument {
  std::vector<KvNode> roots;

  [[nodiscard]] std::vector<const KvNode*> GetRoots(std::string_view k) const {
    std::vector<const KvNode*> result;
    for (const auto& root : roots)
      if (root.key == k)
        result.push_back(&root);
    return result;
  }
};

struct ParseError {
  std::string message;
  int line = 0;

  [[nodiscard]] std::string Format() const {
    return std::format("KV parse error (line {}): {}", line, message);
  }
};

[[nodiscard]] std::expected<KvDocument, ParseError>
Parse(std::string_view source);
[[nodiscard]] std::expected<KvDocument, ParseError>
ParseFile(std::string_view path);

} // namespace hoss::kv

#endif // HOSS_KEYVALUES_HPP
