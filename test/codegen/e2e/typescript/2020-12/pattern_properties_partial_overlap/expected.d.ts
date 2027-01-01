export type Partial_0 = _Partial_0;

export type Partial_5 = number;

export type Partial_4 = boolean;

export type Partial_3 = string;

export type Partial_1 = never;

export type Partial_0Id = Partial_5;

export type Partial_0Y = Partial_5;

export type Partial_0XInternal = Partial_4;

export type Partial_0X = Partial_3;

export type Partial_0AdditionalProperties = Partial_1;

export interface _Partial_0 {
  "id": Partial_0Id;
  [key: `x-${string}`]: Partial_0X;
  [key: `x-internal-${string}`]: Partial_0XInternal & Partial_0X;
  [key: `y-${string}`]: Partial_0Y;
}

export type Partial = Partial_0;
