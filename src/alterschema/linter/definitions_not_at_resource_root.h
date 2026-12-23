class DefinitionsNotAtResourceRoot final : public SchemaTransformRule {
public:
  using mutates = std::false_type;
  using reframe_after_transform = std::false_type;

  DefinitionsNotAtResourceRoot()
      : SchemaTransformRule{
            "definitions_not_at_resource_root",
            "Schema definitions in `$defs` or `definitions` should only be "
            "declared at the root of a schema resource"} {
  }

  [[nodiscard]] auto
  condition(const sourcemeta::core::JSON &schema,
            const sourcemeta::core::JSON &,
            const sourcemeta::core::SchemaVocabularies &vocabularies,
            const sourcemeta::core::SchemaFrame &frame,
            const sourcemeta::core::SchemaFrame::Location &location,
            const sourcemeta::core::SchemaWalker &,
            const sourcemeta::core::SchemaResolver &) const
      -> SchemaTransformRule::Result override {
    ONLY_CONTINUE_IF(schema.is_object() && location.parent.has_value());
    const bool has_modern_core{vocabularies.contains_any(
        {SchemaVocabularies::Known::JSON_SCHEMA_2020_12_CORE,
         SchemaVocabularies::Known::JSON_SCHEMA_2019_09_CORE})};
    const bool has_defs{has_modern_core && schema.defines("$defs")};
    const bool has_definitions{
        (has_modern_core ||
         vocabularies.contains_any(
             {SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_7,
              SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_7_HYPER,
              SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_6,
              SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_6_HYPER,
              SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_4,
              SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_4_HYPER,
              SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_3,
              SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_3_HYPER})) &&
        schema.defines("definitions")};
    ONLY_CONTINUE_IF(has_defs || has_definitions);

    // A subschema that introduces a resource is also recorded as a pointer
    // into its enclosing resource, so look for the resource entry explicitly
    ONLY_CONTINUE_IF(
        !frame
             .traverse(location.pointer,
                       sourcemeta::core::SchemaFrame::LocationType::Resource)
             .has_value());

    if (has_defs && has_definitions) {
      return applies_to_keywords("$defs", "definitions");
    }

    if (has_defs) {
      return applies_to_keywords("$defs");
    }

    return applies_to_keywords("definitions");
  }
};
