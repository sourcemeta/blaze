export type Schema_0 = _Schema_0;

export type Schema_9_3 = Schema_13;

export type Schema_9_2 = Schema_12;

export type Schema_9_1 = Schema_11;

export type Schema_9_0 = Schema_10;

export type Schema_9 =
  Schema_9_0 |
  Schema_9_1 |
  Schema_9_2 |
  Schema_9_3;

export type Schema_8 = {
  "type": "complex",
  "value": 123
};

export type Schema_7 = "simple";

export type Schema_6_1 = Schema_8;

export type Schema_6_0 = Schema_7;

export type Schema_6 =
  Schema_6_0 |
  Schema_6_1;

export type Schema_5 = [ 1, 2, 3 ];

export type Schema_4 = 1;

export type Schema_3_1 = Schema_5;

export type Schema_3_0 = Schema_4;

export type Schema_3 =
  Schema_3_0 |
  Schema_3_1;

export type Schema_14 = "foo" | "bar" | "baz";

export type Schema_13 = null;

export type Schema_12 = true;

export type Schema_11 = 42;

export type Schema_10 = "active";

export type Schema_1 = never;

export type Schema_0SimpleEnum = Schema_14;

export type Schema_0MixedEnum = Schema_9;

export type Schema_0EnumWithObject = Schema_6;

export type Schema_0EnumWithArray = Schema_3;

export type Schema_0AdditionalProperties = Schema_1;

export interface _Schema_0 {
  "simpleEnum"?: Schema_0SimpleEnum;
  "mixedEnum"?: Schema_0MixedEnum;
  "enumWithObject"?: Schema_0EnumWithObject;
  "enumWithArray"?: Schema_0EnumWithArray;
}

export type Schema = Schema_0;
