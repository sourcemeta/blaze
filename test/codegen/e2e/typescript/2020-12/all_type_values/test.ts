import {
  _AllTypes_0,
  AllTypes_11,
  AllTypes_10,
  AllTypes_7,
  AllTypes_3
} from "./expected";

const minimal: _AllTypes_0 = {
  stringField: "hello",
  numberField: 3.14,
  integerField: 42,
  booleanField: true,
  nullField: null,
  arrayField: [ "a", "b", "c" ],
  objectField: {}
};

const complete: _AllTypes_0 = {
  stringField: "hello",
  numberField: -123.456,
  integerField: 0,
  booleanField: false,
  nullField: null,
  arrayField: [],
  objectField: { nested: "value" },
  multiType: "string value",
  nestedTypes: {
    deepBoolean: true,
    deepNull: null,
    deepInteger: 100
  }
};

const multiTypeString: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {},
  multiType: "hello world"
};

const multiTypeNumber: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {},
  multiType: 42.5
};

const multiTypeNull: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {},
  multiType: null
};

const invalidStringField: _AllTypes_0 = {
  // @ts-expect-error
  stringField: 123,
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {}
};

const invalidNumberField: _AllTypes_0 = {
  stringField: "test",
  // @ts-expect-error
  numberField: "3.14",
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {}
};

const invalidIntegerField: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  // @ts-expect-error
  integerField: "42",
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {}
};

const invalidBooleanField: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  // @ts-expect-error
  booleanField: "true",
  nullField: null,
  arrayField: [],
  objectField: {}
};

const invalidNullFieldString: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  // @ts-expect-error
  nullField: "not null",
  arrayField: [],
  objectField: {}
};

const invalidNullFieldUndefined: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  // @ts-expect-error
  nullField: undefined,
  arrayField: [],
  objectField: {}
};

const invalidArrayItems: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  // @ts-expect-error
  arrayField: [ 1, 2, 3 ],
  objectField: {}
};

// @ts-expect-error
const missingRequired: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: []
};

const invalidMultiType: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {},
  // @ts-expect-error
  multiType: true
};

const invalidMultiTypeArray: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {},
  // @ts-expect-error
  multiType: [ 1, 2, 3 ]
};

const invalidObjectFieldExtra: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {
    nested: "ok",
    // @ts-expect-error
    extra: "not allowed"
  }
};

const invalidObjectFieldType: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {
    // @ts-expect-error
    nested: 123
  }
};

const invalidNestedTypesExtra: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {},
  nestedTypes: {
    deepBoolean: true,
    // @ts-expect-error
    extra: "not allowed"
  }
};

const invalidNestedTypesBoolean: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {},
  nestedTypes: {
    // @ts-expect-error
    deepBoolean: "yes"
  }
};

const invalidNestedTypesNull: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {},
  nestedTypes: {
    // @ts-expect-error
    deepNull: "null"
  }
};

const invalidNestedTypesInteger: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {},
  nestedTypes: {
    // @ts-expect-error
    deepInteger: "100"
  }
};

const invalidRootExtra: _AllTypes_0 = {
  stringField: "test",
  numberField: 1,
  integerField: 1,
  booleanField: true,
  nullField: null,
  arrayField: [],
  objectField: {},
  // @ts-expect-error
  unknownField: "not allowed"
};

const arrayField: AllTypes_3 = [ "a", "b" ];
// @ts-expect-error
const invalidArrayFieldType: AllTypes_3 = [ 1, 2 ];

const multiType1: AllTypes_7 = "string";
const multiType2: AllTypes_7 = 42;
const multiType3: AllTypes_7 = null;
// @ts-expect-error
const invalidMultiTypeStandalone: AllTypes_7 = true;

const objectField: AllTypes_11 = {};
const objectField2: AllTypes_11 = { nested: "value" };
// @ts-expect-error
const invalidObjectFieldStandalone: AllTypes_11 = { nested: 123 };

const nestedTypes: AllTypes_10 = {};
const nestedTypes2: AllTypes_10 = { deepBoolean: false, deepNull: null, deepInteger: 50 };
// @ts-expect-error
const invalidNestedTypesStandalone: AllTypes_10 = { deepBoolean: "yes" };
