export type MixedFallback_0 = _MixedFallback_0;

export type MixedFallback_3 = string;

export type MixedFallback_2 = number;

export type MixedFallback_1 = unknown;

export type MixedFallback_0X = MixedFallback_3;

export type MixedFallback_0_09 = MixedFallback_2;

export type MixedFallback_0AdditionalProperties = MixedFallback_1;

export interface _MixedFallback_0 {
  [key: `x-${string}`]: MixedFallback_0X;
  [key: string]: unknown | undefined;
}

export type MixedFallback = MixedFallback_0;
