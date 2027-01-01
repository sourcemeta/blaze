import { _EmptyEnum_0, EmptyEnum_1 } from "./expected";


// Valid: the property an empty enumeration describes can only be left out
const valid: _EmptyEnum_0 = {
  name: "foo"
};

// Valid: an absent property reads as undefined
const absent: _EmptyEnum_0 = {
  name: "foo",
  impossible: undefined
};

// Invalid: no value at all satisfies an empty enumeration
const withString: _EmptyEnum_0 = {
  name: "foo",
  // @ts-expect-error - nothing can be assigned to never
  impossible: "bar"
};

const withNull: _EmptyEnum_0 = {
  name: "foo",
  // @ts-expect-error - nothing can be assigned to never
  impossible: null
};

const withNumber: _EmptyEnum_0 = {
  name: "foo",
  // @ts-expect-error - nothing can be assigned to never
  impossible: 0
};

// Invalid: name is required
// @ts-expect-error - name is required
const missingName: _EmptyEnum_0 = {};

// Invalid: extra property (additionalProperties: false)
const extraProperty: _EmptyEnum_0 = {
  name: "foo",
  // @ts-expect-error - extra property not allowed
  extra: "not allowed"
};

// Test the standalone impossible type
// @ts-expect-error - nothing can be assigned to never
const impossible: EmptyEnum_1 = "anything";
