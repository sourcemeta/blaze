class ImplicitContainsKeywords final : public SchemaTransformRule {
public:
  using reframe_after_transform = std::true_type;

  ImplicitContainsKeywords()
      : SchemaTransformRule{"implicit_contains_keywords"} {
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
            {SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR,
             SchemaVocabularies::Known::JSON_SCHEMA_2020_12_APPLICATOR}) &&
        schema.is_object());

    const auto *type{schema.try_at("type")};
    ONLY_CONTINUE_IF(type && type->is_string() && type->to_string() == "array");

    if (schema.defines("contains")) {
      ONLY_CONTINUE_IF(!schema.defines("minContains"));
    } else {
      ONLY_CONTINUE_IF(!schema.defines("minContains") &&
                       !schema.defines("maxContains"));
      // Only a dialect that reads `contains` as evaluating what it matched
      // stands to make an `unevaluatedItems` vacuous by gaining one. The
      // keyword that would read it answers in whatever dialect states it,
      // which need not be the one in force here
      if (vocabularies.contains(
              SchemaVocabularies::Known::JSON_SCHEMA_2020_12_APPLICATOR)) {
        ONLY_CONTINUE_IF(!unevaluated_in_scope(schema, vocabularies, root,
                                               frame, location, walker,
                                               resolver, "unevaluatedItems"));
      }
    }

    return true;
  }

  auto transform(sourcemeta::core::JSON &schema) const -> void override {
    if (!schema.defines("contains")) {
      schema.assign("contains", sourcemeta::core::JSON{true});
      schema.assign("minContains", sourcemeta::core::JSON{0});
    } else {
      schema.assign("minContains", sourcemeta::core::JSON{1});
    }
  }
};
