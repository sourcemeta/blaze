export type AllTypes_0 = _AllTypes_0;

export type AllTypes_9 = null;

export type AllTypes_8 = number;

export type AllTypes_7_2 = AllTypes_9;

export type AllTypes_7_1 = AllTypes_8;

export type AllTypes_7_0 = AllTypes_4;

export type AllTypes_7 =
  AllTypes_7_0 |
  AllTypes_7_1 |
  AllTypes_7_2;

export type AllTypes_6 = number;

export type AllTypes_5 = boolean;

export type AllTypes_4 = string;

export type AllTypes_3Items = AllTypes_4;

export type AllTypes_3 = AllTypes_3Items[];

export type AllTypes_11Nested = AllTypes_4;

export type AllTypes_11AdditionalProperties = AllTypes_1;

export interface AllTypes_11 {
  "nested"?: AllTypes_11Nested;
}

export type AllTypes_10DeepNull = AllTypes_9;

export type AllTypes_10DeepInteger = AllTypes_6;

export type AllTypes_10DeepBoolean = AllTypes_5;

export type AllTypes_10AdditionalProperties = AllTypes_1;

export interface AllTypes_10 {
  "deepBoolean"?: AllTypes_10DeepBoolean;
  "deepNull"?: AllTypes_10DeepNull;
  "deepInteger"?: AllTypes_10DeepInteger;
}

export type AllTypes_1 = never;

export type AllTypes_0StringField = AllTypes_4;

export type AllTypes_0ObjectField = AllTypes_11;

export type AllTypes_0NumberField = AllTypes_8;

export type AllTypes_0NullField = AllTypes_9;

export type AllTypes_0NestedTypes = AllTypes_10;

export type AllTypes_0MultiType = AllTypes_7;

export type AllTypes_0IntegerField = AllTypes_6;

export type AllTypes_0BooleanField = AllTypes_5;

export type AllTypes_0ArrayField = AllTypes_3;

export type AllTypes_0AdditionalProperties = AllTypes_1;

export interface _AllTypes_0 {
  "stringField": AllTypes_0StringField;
  "numberField": AllTypes_0NumberField;
  "integerField": AllTypes_0IntegerField;
  "booleanField": AllTypes_0BooleanField;
  "nullField": AllTypes_0NullField;
  "arrayField": AllTypes_0ArrayField;
  "objectField": AllTypes_0ObjectField;
  "multiType"?: AllTypes_0MultiType;
  "nestedTypes"?: AllTypes_0NestedTypes;
}

export type AllTypes = AllTypes_0;
