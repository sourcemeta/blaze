export type Schema_0 = _Schema_0;

export type Schema_2 = string;

export type Schema_1 = unknown;

export type Schema_0X = Schema_2;

export type Schema_0AdditionalProperties = Schema_1;

export interface _Schema_0 {
  [key: `x-${string}`]: Schema_0X;
  [key: string]: unknown | undefined;
}

export type Schema = Schema_0;
