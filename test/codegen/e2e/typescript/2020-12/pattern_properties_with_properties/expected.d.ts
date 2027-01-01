export type Extensible_0 = _Extensible_0;

export type Extensible_2 = string;

export type Extensible_1 = unknown;

export type Extensible_0Name = Extensible_2;

export type Extensible_0X = Extensible_2;

export type Extensible_0AdditionalProperties = Extensible_1;

export interface _Extensible_0 {
  "name": Extensible_0Name;
  [key: `x-${string}`]: Extensible_0X;
  [key: string]: unknown | undefined;
}

export type Extensible = Extensible_0;
