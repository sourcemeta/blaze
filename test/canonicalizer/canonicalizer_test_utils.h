#ifndef SOURCEMETA_BLAZE_CANONICALIZER_TEST_UTILS_H_
#define SOURCEMETA_BLAZE_CANONICALIZER_TEST_UTILS_H_

#include <sourcemeta/blaze/canonicalizer.h>
#include <sourcemeta/blaze/evaluator.h>
#include <sourcemeta/core/json.h>
#include <sourcemeta/core/jsonschema.h>

#include <string_view> // std::string_view

static auto canonicalizer_test_resolver(std::string_view identifier)
    -> sourcemeta::core::SchemaResolverResult {
  if (identifier ==
      "https://sourcemeta.com/2020-12-custom-vocabulary-optional") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://sourcemeta.com/2020-12-custom-vocabulary-optional",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://sourcemeta.com/2020-12-custom-vocabulary-optional": false
      }
    })JSON");
  } else if (identifier == "https://sourcemeta.com/json-schema.org/"
                           "draft-06/2020-12-vocabularies") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://sourcemeta.com/json-schema.org/draft-06/2020-12-vocabularies",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://json-schema.org/draft/2020-12/vocab/applicator": true,
        "https://json-schema.org/draft/2020-12/vocab/validation": true,
        "https://json-schema.org/draft/2020-12/vocab/meta-data": true
      }
    })JSON");
  } else if (identifier == "https://example.com") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "type": "string"
    })JSON");
  } else if (identifier == "https://example.com/external") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com/external",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "type": "string"
    })JSON");
  } else if (identifier == "https://example.com/external-with-defs") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com/external-with-defs",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$defs": {
        "foo": { "type": "string" }
      }
    })JSON");
  } else if (identifier == "https://example.com/external-with-anchor") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com/external-with-anchor",
      "$schema": "https://json-schema.org/draft/2019-09/schema",
      "$defs": {
        "text": { "$anchor": "text", "type": "string" }
      }
    })JSON");
  } else if (identifier == "ref.schema.json") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "ref.schema.json",
      "$schema": "https://json-schema.org/draft/2020-12/schema"
    })JSON");
    // The documents that the Draft 3 fixtures reach out of themselves for.
    // Each says something of its own, so that an instance put to a document
    // before and after canonicalisation is put to the same thing either way
  } else if (identifier == "https://example.com/other.json") {
    return sourcemeta::core::parse_json(R"JSON({
      "$schema": "http://json-schema.org/draft-03/schema#",
      "id": "https://example.com/other.json",
      "type": "string"
    })JSON");
  } else if (identifier == "https://example.com/dir/other.json") {
    return sourcemeta::core::parse_json(R"JSON({
      "$schema": "http://json-schema.org/draft-03/schema#",
      "id": "https://example.com/dir/other.json",
      "type": "string"
    })JSON");
  } else if (identifier == "https://example.com/x.json") {
    return sourcemeta::core::parse_json(R"JSON({
      "$schema": "http://json-schema.org/draft-03/schema#",
      "id": "https://example.com/x.json",
      "type": "number"
    })JSON");
  } else if (identifier == "https://example.com/y.json") {
    return sourcemeta::core::parse_json(R"JSON({
      "$schema": "http://json-schema.org/draft-03/schema#",
      "id": "https://example.com/y.json",
      "type": "boolean"
    })JSON");
  } else if (identifier == "https://example.com/ref.json") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com/ref.json",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "type": "integer"
    })JSON");
  } else if (identifier ==
             "https://sourcemeta.com/2020-12-validation-without-applicator") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://sourcemeta.com/2020-12-validation-without-applicator",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://json-schema.org/draft/2020-12/vocab/validation": true
      }
    })JSON");
  } else if (identifier ==
             "https://sourcemeta.com/2020-12-applicator-without-validation") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://sourcemeta.com/2020-12-applicator-without-validation",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://json-schema.org/draft/2020-12/vocab/applicator": true
      }
    })JSON");
  } else if (identifier ==
             "https://example.com/unsupported-vocabulary-metaschema") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com/unsupported-vocabulary-metaschema",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://json-schema.org/draft/2020-12/vocab/applicator": true,
        "https://json-schema.org/draft/2020-12/vocab/validation": true,
        "https://json-schema.org/draft/2020-12/vocab/meta-data": true,
        "https://example.com/vocab/unsupported-fictional": true
      }
    })JSON");
  } else {
    return sourcemeta::core::schema_resolver(identifier);
  }
}

// Besides the expected result, every case checks that canonicalising the
// result again does nothing. A canonical form that is not a fixpoint would
// mean the same schema has more than one canonical spelling
#define CANONICALIZE_AND_VALIDATE(document, expected, compiled_template)       \
  {                                                                            \
    sourcemeta::blaze::canonicalize(document, sourcemeta::core::schema_walker, \
                                    canonicalizer_test_resolver);              \
    EXPECT_EQ(document, expected);                                             \
    sourcemeta::blaze::Evaluator _evaluator;                                   \
    EXPECT_TRUE(_evaluator.validate(compiled_template, document));             \
    auto _again{document};                                                     \
    sourcemeta::blaze::canonicalize(_again, sourcemeta::core::schema_walker,   \
                                    canonicalizer_test_resolver);              \
    EXPECT_EQ(_again, document);                                               \
  }

// A dialect that forbids identifying itself cannot say which one it is from
// inside the document, so it arrives from the outside instead
#define CANONICALIZE_WITH_DIALECT_AND_VALIDATE(                                \
    document, expected, default_dialect, compiled_template)                    \
  {                                                                            \
    sourcemeta::blaze::canonicalize(document, sourcemeta::core::schema_walker, \
                                    canonicalizer_test_resolver,               \
                                    (default_dialect));                        \
    EXPECT_EQ(document, expected);                                             \
    sourcemeta::blaze::Evaluator _evaluator;                                   \
    EXPECT_TRUE(_evaluator.validate(compiled_template, document));             \
    auto _again{document};                                                     \
    sourcemeta::blaze::canonicalize(_again, sourcemeta::core::schema_walker,   \
                                    canonicalizer_test_resolver,               \
                                    (default_dialect));                        \
    EXPECT_EQ(_again, document);                                               \
  }

// A document this pass does not cover is turned down exactly as it came in,
// so that no caller is handed one the rules got halfway through
#define CANONICALIZE_AND_EXPECT_REJECTION(document, message)                   \
  {                                                                            \
    const auto _original{document};                                            \
    try {                                                                      \
      sourcemeta::blaze::canonicalize(document,                                \
                                      sourcemeta::core::schema_walker,         \
                                      canonicalizer_test_resolver);            \
      FAIL();                                                                  \
    } catch (const sourcemeta::core::SchemaError &_error) {                    \
      EXPECT_STREQ(_error.what(), (message));                                  \
      EXPECT_EQ(document, _original);                                          \
    } catch (...) {                                                            \
      FAIL();                                                                  \
    }                                                                          \
  }

// The same, for a document that declares no dialect of its own and is read in
// the one the caller offers alongside
#define CANONICALIZE_WITH_DIALECT_AND_EXPECT_REJECTION(                        \
    document, default_dialect, message)                                        \
  {                                                                            \
    const auto _original{document};                                            \
    try {                                                                      \
      sourcemeta::blaze::canonicalize(                                         \
          document, sourcemeta::core::schema_walker,                           \
          canonicalizer_test_resolver, (default_dialect));                     \
      FAIL();                                                                  \
    } catch (const sourcemeta::core::SchemaError &_error) {                    \
      EXPECT_STREQ(_error.what(), (message));                                  \
      EXPECT_EQ(document, _original);                                          \
    } catch (...) {                                                            \
      FAIL();                                                                  \
    }                                                                          \
  }

#endif
