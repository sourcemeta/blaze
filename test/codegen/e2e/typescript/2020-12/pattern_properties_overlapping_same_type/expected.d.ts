export type SameType_0 = _SameType_0;

export type SameType_3 = string;

export type SameType_1 = never;

export type SameType_0XData = SameType_3;

export type SameType_0X = SameType_3;

export type SameType_0AdditionalProperties = SameType_1;

export interface _SameType_0 {
  [key: `x-${string}`]: SameType_0X;
  [key: `x-data-${string}`]: SameType_0XData & SameType_0X;
}

export type SameType = SameType_0;
