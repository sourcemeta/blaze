import { _StrictPerson_0 } from "./expected";

// Valid: required name only
const person1: _StrictPerson_0 = {
  name: "John Doe"
};

// Valid: name and optional age
const person2: _StrictPerson_0 = {
  name: "Jane Doe",
  age: 25
};

// Invalid: name must be string
const person3: _StrictPerson_0 = {
  // @ts-expect-error
  name: 123
};

// Invalid: age must be number
const person4: _StrictPerson_0 = {
  name: "John",
  // @ts-expect-error
  age: "twenty"
};

// Invalid: missing required name
// @ts-expect-error
const person5: _StrictPerson_0 = {
  age: 30
};

// Invalid: extra string property should be rejected
const person6: _StrictPerson_0 = {
  name: "John",
  // @ts-expect-error
  nickname: "Johnny"
};

// Invalid: extra number property should be rejected
const person7: _StrictPerson_0 = {
  name: "John",
  // @ts-expect-error
  score: 100
};

// Invalid: extra boolean property should be rejected
const person8: _StrictPerson_0 = {
  name: "John",
  // @ts-expect-error
  active: true
};

// Invalid: extra null property should be rejected
const person9: _StrictPerson_0 = {
  name: "John",
  // @ts-expect-error
  nothing: null
};

// Invalid: extra array property should be rejected
const person10: _StrictPerson_0 = {
  name: "John",
  // @ts-expect-error
  tags: [ "a", "b" ]
};

// Invalid: extra object property should be rejected
const person11: _StrictPerson_0 = {
  name: "John",
  // @ts-expect-error
  metadata: { foo: "bar" }
};
