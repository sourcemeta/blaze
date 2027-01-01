export type Overlap_0 = _Overlap_0;

export type Overlap_4 = number;

export type Overlap_3 = string;

export type Overlap_1 = never;

export type Overlap_0XData = Overlap_4;

export type Overlap_0X = Overlap_3;

export type Overlap_0AdditionalProperties = Overlap_1;

export interface _Overlap_0 {
  [key: `x-${string}`]: Overlap_0X;
  [key: `x-data-${string}`]: Overlap_0XData & Overlap_0X;
}

export type Overlap = Overlap_0;
