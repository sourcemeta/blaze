export type ConstTest_0 = _ConstTest_0;

export type ConstTest_9 = null;

export type ConstTest_8 = "fixed";

export type ConstTest_7 = 100;

export type ConstTest_6FixedValue = ConstTest_8;

export type ConstTest_6FixedNumber = ConstTest_7;

export type ConstTest_6AdditionalProperties = ConstTest_1;

export interface ConstTest_6 {
  "fixedValue"?: ConstTest_6FixedValue;
  "fixedNumber"?: ConstTest_6FixedNumber;
}

export type ConstTest_5 = "production";

export type ConstTest_4 = true;

export type ConstTest_3 = 42;

export type ConstTest_11 = "1.0.0";

export type ConstTest_10 = false;

export type ConstTest_1 = never;

export type ConstTest_0Version = ConstTest_11;

export type ConstTest_0OptionalFlag = ConstTest_10;

export type ConstTest_0Nothing = ConstTest_9;

export type ConstTest_0Nested = ConstTest_6;

export type ConstTest_0Mode = ConstTest_5;

export type ConstTest_0Enabled = ConstTest_4;

export type ConstTest_0Count = ConstTest_3;

export type ConstTest_0AdditionalProperties = ConstTest_1;

export interface _ConstTest_0 {
  "version": ConstTest_0Version;
  "enabled": ConstTest_0Enabled;
  "mode": ConstTest_0Mode;
  "count": ConstTest_0Count;
  "nothing": ConstTest_0Nothing;
  "optionalFlag"?: ConstTest_0OptionalFlag;
  "nested"?: ConstTest_0Nested;
}

export type ConstTest = ConstTest_0;
