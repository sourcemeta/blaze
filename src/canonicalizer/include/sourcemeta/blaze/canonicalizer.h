#ifndef SOURCEMETA_BLAZE_CANONICALIZER_H_
#define SOURCEMETA_BLAZE_CANONICALIZER_H_

/// @defgroup canonicalizer Canonicalizer
/// @brief Rewrite a JSON Schema into its analysis-canonical form.
///
/// This functionality is included as follows:
///
/// ```cpp
/// #include <sourcemeta/blaze/canonicalizer.h>
/// ```

#ifndef SOURCEMETA_BLAZE_CANONICALIZER_EXPORT
#include <sourcemeta/blaze/canonicalizer_export.h>
#endif

#include <sourcemeta/core/json.h>
#include <sourcemeta/core/jsonschema.h>

#include <string_view> // std::string_view

namespace sourcemeta::blaze {

/// @ingroup canonicalizer
/// Rewrite the given schema, in place, into its analysis-canonical form. For
/// example:
///
/// ```cpp
/// #include <sourcemeta/blaze/canonicalizer.h>
/// #include <sourcemeta/core/jsonschema.h>
///
/// auto schema = sourcemeta::core::parse_json(R"JSON({
///   "$schema": "http://json-schema.org/draft-03/schema#",
///   "type": "boolean"
/// })JSON");
///
/// sourcemeta::blaze::canonicalize(schema, sourcemeta::core::schema_walker,
///                                 sourcemeta::core::schema_resolver);
/// ```
///
/// Up to Draft 7, a reference takes the place of every keyword that sits
/// beside it. A document that puts one at the top and says anything else
/// there leaves the given schema untouched and throws
/// sourcemeta::core::SchemaError, as bundling does.
///
/// The dialects older than Draft 3 are not supported. A document read in one
/// of them, or embedding a resource that is, likewise leaves the given schema
/// untouched and throws sourcemeta::core::SchemaError. Such a document is
/// turned down whether it names that dialect itself or is handed it as the
/// default dialect.
///
/// The result answers for the schema as the top of a validation, not as a
/// component another schema reaches into. Identifiers and names are resolved
/// away, so nothing outside can address a part of the result any longer, and
/// from 2019-09 on a document that resolves a reference while an instance is
/// being read loses more than an address: `$recursiveRef` picks its target by
/// asking which anchored resource the evaluation entered first, and settling
/// that question is what lets the keyword be written as an ordinary reference
/// at all. An outer document that reached in carrying one of its own would have
/// supplied that answer, so the result holds the answer for this schema read on
/// its own. Canonicalise what is about to be compiled, and keep the schema as
/// it was written for anyone to publish or reference.
SOURCEMETA_BLAZE_CANONICALIZER_EXPORT
auto canonicalize(sourcemeta::core::JSON &schema,
                  const sourcemeta::core::SchemaWalker &walker,
                  const sourcemeta::core::SchemaResolver &resolver,
                  const std::string_view default_dialect = "",
                  const std::string_view default_id = "") -> void;

} // namespace sourcemeta::blaze

#endif
