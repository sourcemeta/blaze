import { _MyObject_0 } from "./expected";

// Valid: empty object
const empty: _MyObject_0 = {};

// Valid: with optional foo
const withFoo: _MyObject_0 = {
  foo: "hello"
};

// Invalid: foo must be string
const invalidFoo: _MyObject_0 = {
  // @ts-expect-error
  foo: 123
};

// Valid: with extra properties (additionalProperties not set means any allowed)
const withExtra: _MyObject_0 = {
  foo: "hello",
  bar: "extra"
};

// Assignment from variable should work (TypeScript allows this)
const extraData = { foo: "hello", bar: "extra", count: 42 };
const assignedFromVariable: _MyObject_0 = extraData;
