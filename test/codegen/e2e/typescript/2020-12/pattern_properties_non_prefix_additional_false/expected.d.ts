export type StrictFallback_0 = _StrictFallback_0;

export type StrictFallback_4 = string;

export type StrictFallback_3 = number;

export type StrictFallback_1 = never;

export type StrictFallback_0Name = StrictFallback_4;

export type StrictFallback_0AZ_id = StrictFallback_3;

export type StrictFallback_0AdditionalProperties = StrictFallback_1;

export interface _StrictFallback_0 {
  "name"?: StrictFallback_0Name;
  [key: string]:
    // As a notable limitation, TypeScript requires index signatures
    // to also include the types of all of its properties, so we must
    // match a superset of what JSON Schema allows
    StrictFallback_0Name |
    StrictFallback_0AZ_id |
    undefined;
}

export type StrictFallback = StrictFallback_0;
