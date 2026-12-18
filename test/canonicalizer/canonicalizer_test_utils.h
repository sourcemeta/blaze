#ifndef SOURCEMETA_BLAZE_CANONICALIZER_TEST_UTILS_H_
#define SOURCEMETA_BLAZE_CANONICALIZER_TEST_UTILS_H_

#include <sourcemeta/blaze/canonicalizer.h>
#include <sourcemeta/blaze/evaluator.h>
#include <sourcemeta/core/json.h>
#include <sourcemeta/core/jsonschema.h>

#include <string_view> // std::string_view

// The documents the remaining cases in this directory reach out of themselves
// for. A case driven by a JSON fixture names what it reaches for in the
// fixture itself, so nothing here answers for one of those
static auto canonicalizer_test_resolver(std::string_view identifier)
    -> sourcemeta::core::SchemaResolverResult {
  if (identifier == "https://example.com") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "type": "string"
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
