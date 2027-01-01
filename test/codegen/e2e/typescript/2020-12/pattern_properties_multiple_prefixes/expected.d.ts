export type MultiPattern_0 = _MultiPattern_0;

export type MultiPattern_3 = string;

export type MultiPattern_2 = number;

export type MultiPattern_1 = unknown;

export type MultiPattern_0X = MultiPattern_3;

export type MultiPattern_0Data = MultiPattern_2;

export type MultiPattern_0AdditionalProperties = MultiPattern_1;

export interface _MultiPattern_0 {
  [key: `x-${string}`]: MultiPattern_0X;
  [key: `data-${string}`]: MultiPattern_0Data;
  [key: string]: unknown | undefined;
}

export type MultiPattern = MultiPattern_0;
