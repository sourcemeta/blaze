import {
  _Schema_0,
  Schema_14,
  Schema_9,
  Schema_6,
  Schema_3
} from "./expected";


// Valid: simple string enum values
const simple1: Schema_14 = "foo";
const simple2: Schema_14 = "bar";
const simple3: Schema_14 = "baz";

// Invalid: wrong string for simple enum
// @ts-expect-error - must be "foo" | "bar" | "baz"
const simpleInvalid: Schema_14 = "invalid";

// Valid: mixed enum values
const mixed1: Schema_9 = "active";
const mixed2: Schema_9 = 42;
const mixed3: Schema_9 = true;
const mixed4: Schema_9 = null;

// Invalid: wrong value for mixed enum
// @ts-expect-error - must be "active" | 42 | true | null
const mixedInvalid: Schema_9 = "inactive";

// Valid: enum with object value
const withObj1: Schema_6 = "simple";
const withObj2: Schema_6 = { type: "complex", value: 123 };

// Invalid: completely wrong type for enum with object
// @ts-expect-error - must be "simple" or the exact object literal
const withObjInvalid: Schema_6 = "wrong";

// Valid: enum with array value
const withArr1: Schema_3 = 1;
const withArr2: Schema_3 = [ 1, 2, 3 ];

// Invalid: wrong array
// @ts-expect-error - must be exactly [1, 2, 3]
const withArrInvalid: Schema_3 = [ 1, 2 ];

// Valid: full schema object
const fullSchema: _Schema_0 = {
  simpleEnum: "foo",
  mixedEnum: 42,
  enumWithObject: { type: "complex", value: 123 },
  enumWithArray: [ 1, 2, 3 ]
};

// Valid: partial schema
const partialSchema: _Schema_0 = {
  simpleEnum: "bar"
};

// Valid: empty schema (all optional)
const emptySchema: _Schema_0 = {};
