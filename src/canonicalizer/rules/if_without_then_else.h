class IfWithoutThenElse final : public SchemaTransformRule {
private:
  // NOLINTNEXTLINE(cert-err58-cpp,bugprone-throwing-static-initialization)
  static inline const std::string KEYWORD{"if"};

public:
  using reframe_after_transform = std::true_type;

  IfWithoutThenElse() : SchemaTransformRule{"if_without_then_else"} {
  }

  [[nodiscard]] auto condition(
      const sourcemeta::core::JSON &schema, const sourcemeta::core::JSON &root,
      const sourcemeta::core::SchemaVocabularies &vocabularies,
      const sourcemeta::core::SchemaFrame &frame,
      const sourcemeta::core::SchemaFrame::Location &location,
      const sourcemeta::core::SchemaWalker &walker,
      const sourcemeta::core::SchemaResolver &resolver) const -> bool override {
    ONLY_CONTINUE_IF(
        vocabularies.contains_any(
            {SchemaVocabularies::Known::JSON_SCHEMA_2020_12_APPLICATOR,
             SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR,
             SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_7}) &&
        schema.is_object() && schema.defines(KEYWORD) &&
        !schema.defines("then") && !schema.defines("else"));
    ONLY_CONTINUE_IF(!frame.has_references_through(
        location.pointer,
        sourcemeta::core::WeakPointer::Token{std::cref(KEYWORD)}));

    // Without a `then` or an `else` to choose between, this keyword asserts
    // nothing, but it still states the annotations of whatever holds against
    // it, and an unevaluated keyword in scope reads those. Taking it away would
    // take them with it and leave more of the instance looking unevaluated
    ONLY_CONTINUE_IF(
        !unevaluated_in_scope(schema, vocabularies, root, frame, location,
                              walker, resolver, "unevaluatedItems") &&
        !unevaluated_in_scope(schema, vocabularies, root, frame, location,
                              walker, resolver, "unevaluatedProperties"));
    return true;
  }

  auto transform(sourcemeta::core::JSON &schema) const -> void override {
    schema.erase(KEYWORD);
  }
};
