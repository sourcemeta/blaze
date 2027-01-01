import { _Person_0 } from "./expected";

const test1: _Person_0 = {
  name: "John Doe"
};

const test2: _Person_0 = {
  // @ts-expect-error
  name: 123
};

const test3: _Person_0 = {
  name: "John Doe",
  age: 30
};

const test4: _Person_0 = {
  name: "John Doe",
  age: 30,
  extra: "foo"
};

// @ts-expect-error name is required
const test5: _Person_0 = {
  extra: "foo"
};

const test6: _Person_0 = {
  name: "John Doe",
  age: 30,
  // @ts-expect-error
  extra: true
};
