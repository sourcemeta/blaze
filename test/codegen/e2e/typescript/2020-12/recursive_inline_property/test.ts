import { _Chain_0, Chain_3 } from "./expected";


// Valid: a chain of one link
const single: _Chain_0 = {
  head: {
    value: "only"
  }
};

// Valid: a chain that goes on
const several: _Chain_0 = {
  head: {
    value: "first",
    next: {
      value: "second",
      next: {
        value: "third"
      }
    }
  }
};

// Valid: a link on its own, named by the type the property declares
const link: Chain_3 = {
  value: "link",
  next: {
    value: "next"
  }
};

// Invalid: the head is required
// @ts-expect-error - head is required
const headless: _Chain_0 = {};

// Invalid: wrong type for the value of a link
const wrongValueType: _Chain_0 = {
  head: {
    // @ts-expect-error - value must be string
    value: 123
  }
};

// Invalid: what follows a link is a link
const wrongNextType: _Chain_0 = {
  head: {
    value: "first",
    // @ts-expect-error - next must be a link
    next: "second"
  }
};

// Invalid: extra property on a link (additionalProperties: false)
const extraProperty: _Chain_0 = {
  head: {
    value: "first",
    // @ts-expect-error - extra property not allowed
    extra: true
  }
};
