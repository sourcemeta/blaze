export type Hybrid_0 = _Hybrid_0;

export type Hybrid_3 = string;

export type Hybrid_2 = number;

export type Hybrid_1 = boolean;

export type Hybrid_0Name = Hybrid_3;

export type Hybrid_0Age = Hybrid_2;

export type Hybrid_0X = Hybrid_3;

export type Hybrid_0_09_id = Hybrid_2;

export type Hybrid_0AdditionalProperties = Hybrid_1;

export interface _Hybrid_0 {
  "name": Hybrid_0Name;
  "age"?: Hybrid_0Age;
  [key: `x-${string}`]: Hybrid_0X;
  [key: string]:
    // As a notable limitation, TypeScript requires index signatures
    // to also include the types of all of its properties, so we must
    // match a superset of what JSON Schema allows
    Hybrid_0Name |
    Hybrid_0Age |
    Hybrid_0X |
    Hybrid_0_09_id |
    Hybrid_0AdditionalProperties |
    undefined;
}

export type Hybrid = Hybrid_0;
