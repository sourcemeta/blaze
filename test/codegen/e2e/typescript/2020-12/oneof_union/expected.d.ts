export type OneOfTest_0 = _OneOfTest_0;

export type OneOfTest_9 = boolean;

export type OneOfTest_8 = number;

export type OneOfTest_7 = string;

export type OneOfTest_6_2 = OneOfTest_9;

export type OneOfTest_6_1 = OneOfTest_8;

export type OneOfTest_6_0 = OneOfTest_7;

export type OneOfTest_6 =
  OneOfTest_6_0 |
  OneOfTest_6_1 |
  OneOfTest_6_2;

export type OneOfTest_5 = "completed" | "cancelled";

export type OneOfTest_4 = "pending" | "active";

export type OneOfTest_3_1 = OneOfTest_5;

export type OneOfTest_3_0 = OneOfTest_4;

export type OneOfTest_3 =
  OneOfTest_3_0 |
  OneOfTest_3_1;

export type OneOfTest_1 = never;

export type OneOfTest_0Value = OneOfTest_6;

export type OneOfTest_0Status = OneOfTest_3;

export type OneOfTest_0AdditionalProperties = OneOfTest_1;

export interface _OneOfTest_0 {
  "value": OneOfTest_0Value;
  "status"?: OneOfTest_0Status;
}

export type OneOfTest = OneOfTest_0;
