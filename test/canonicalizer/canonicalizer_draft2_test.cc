#include <sourcemeta/core/test.h>

#include <sourcemeta/core/json.h>
#include <sourcemeta/core/jsonschema.h>

#include "canonicalizer_test_utils.h"

// Draft 2 predates the graph form this pass rewrites into, and no suite
// evaluates what the rules would leave behind, so a document written in it is
// turned down. Every spelling of the draft lands on the same base dialect,
// which is what the check reads, so each of them is turned down alike

TEST(dialect) {
  auto document = sourcemeta::core::parse_json(R"JSON({
    "$schema": "http://json-schema.org/draft-02/schema#",
    "type": "boolean"
  })JSON");

  CANONICALIZE_AND_EXPECT_REJECTION(
      document, "Cannot canonicalise a JSON Schema older than Draft 3");
}

TEST(dialect_without_empty_fragment) {
  auto document = sourcemeta::core::parse_json(R"JSON({
    "$schema": "http://json-schema.org/draft-02/schema",
    "type": "boolean"
  })JSON");

  CANONICALIZE_AND_EXPECT_REJECTION(
      document, "Cannot canonicalise a JSON Schema older than Draft 3");
}

TEST(dialect_with_https) {
  auto document = sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft-02/schema#",
    "type": "boolean"
  })JSON");

  CANONICALIZE_AND_EXPECT_REJECTION(
      document, "Cannot canonicalise a JSON Schema older than Draft 3");
}

TEST(hyper_schema_dialect) {
  auto document = sourcemeta::core::parse_json(R"JSON({
    "$schema": "http://json-schema.org/draft-02/hyper-schema#",
    "type": "boolean"
  })JSON");

  CANONICALIZE_AND_EXPECT_REJECTION(
      document, "Cannot canonicalise a JSON Schema older than Draft 3");
}

// The check is put to every resource the document holds rather than to the one
// at the top, as the rules reach an embedded resource just the same
TEST(embedded_in_a_draft7_document) {
  auto document = sourcemeta::core::parse_json(R"JSON({
    "$schema": "http://json-schema.org/draft-07/schema#",
    "definitions": {
      "legacy": {
        "id": "https://example.com/legacy",
        "$schema": "http://json-schema.org/draft-02/schema#",
        "type": "boolean"
      }
    }
  })JSON");

  CANONICALIZE_AND_EXPECT_REJECTION(
      document, "Cannot canonicalise a JSON Schema older than Draft 3");
}
