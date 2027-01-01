export type DataPipeline_0 = _DataPipeline_0;

export type DataPipeline_9 = string;

export type DataPipeline_8_2 = DataPipeline_10;

export type DataPipeline_8_1 = DataPipeline_9;

export type DataPipeline_8_0 = DataPipeline_9;

export type DataPipeline_8Items = DataPipeline_1;

export type DataPipeline_8 = [DataPipeline_8_0, DataPipeline_8_1, DataPipeline_8_2, ...DataPipeline_8Items[]];

export type DataPipeline_7AdditionalProperties = DataPipeline_2;

export type DataPipeline_7 = Record<string, unknown>;

export type DataPipeline_6 = boolean;

export type DataPipeline_5 = null;

export type DataPipeline_42 = "sync" | "async";

export type DataPipeline_41_1 = DataPipeline_42;

export type DataPipeline_41_0 = DataPipeline_9;

export type DataPipeline_41Items = DataPipeline_1;

export type DataPipeline_41 = [DataPipeline_41_0, DataPipeline_41_1, ...DataPipeline_41Items[]];

export type DataPipeline_40_5 = DataPipeline_12;

export type DataPipeline_40_4 = DataPipeline_9;

export type DataPipeline_40_3 = DataPipeline_41;

export type DataPipeline_40_2 = DataPipeline_7;

export type DataPipeline_40_1 = DataPipeline_6;

export type DataPipeline_40_0 = DataPipeline_5;

export type DataPipeline_40 =
  DataPipeline_40_0 |
  DataPipeline_40_1 |
  DataPipeline_40_2 |
  DataPipeline_40_3 |
  DataPipeline_40_4 |
  DataPipeline_40_5;

export type DataPipeline_4_5 = DataPipeline_12;

export type DataPipeline_4_4 = DataPipeline_9;

export type DataPipeline_4_3 = DataPipeline_8;

export type DataPipeline_4_2 = DataPipeline_7;

export type DataPipeline_4_1 = DataPipeline_6;

export type DataPipeline_4_0 = DataPipeline_5;

export type DataPipeline_4 =
  DataPipeline_4_0 |
  DataPipeline_4_1 |
  DataPipeline_4_2 |
  DataPipeline_4_3 |
  DataPipeline_4_4 |
  DataPipeline_4_5;

export type DataPipeline_39_2 = DataPipeline_12;

export type DataPipeline_39_1 = DataPipeline_12;

export type DataPipeline_39_0 = DataPipeline_12;

export type DataPipeline_39Items = DataPipeline_1;

export type DataPipeline_39 = [DataPipeline_39_0, DataPipeline_39_1, DataPipeline_39_2, ...DataPipeline_39Items[]];

export type DataPipeline_38_5 = DataPipeline_12;

export type DataPipeline_38_4 = DataPipeline_9;

export type DataPipeline_38_3 = DataPipeline_39;

export type DataPipeline_38_2 = DataPipeline_7;

export type DataPipeline_38_1 = DataPipeline_6;

export type DataPipeline_38_0 = DataPipeline_5;

export type DataPipeline_38 =
  DataPipeline_38_0 |
  DataPipeline_38_1 |
  DataPipeline_38_2 |
  DataPipeline_38_3 |
  DataPipeline_38_4 |
  DataPipeline_38_5;

export type DataPipeline_37 = "required" | "optional";

export type DataPipeline_36_1 = DataPipeline_5;

export type DataPipeline_36_0 = DataPipeline_37;

export type DataPipeline_36 =
  DataPipeline_36_0 |
  DataPipeline_36_1;

export type DataPipeline_35 = "string" | "number" | "boolean" | "object" | "array";

export type DataPipeline_34TypeName = DataPipeline_9;

export type DataPipeline_34Nullable = DataPipeline_11;

export type DataPipeline_34AdditionalProperties = DataPipeline_1;

export interface DataPipeline_34 {
  "typeName"?: DataPipeline_34TypeName;
  "nullable"?: DataPipeline_34Nullable;
}

export type DataPipeline_33_1 = DataPipeline_36;

export type DataPipeline_33_0 = DataPipeline_35;

export type DataPipeline_33Items = DataPipeline_34;

export type DataPipeline_33 = [DataPipeline_33_0, DataPipeline_33_1, ...DataPipeline_33Items[]];

export type DataPipeline_32_5 = DataPipeline_12;

export type DataPipeline_32_4 = DataPipeline_9;

export type DataPipeline_32_3 = DataPipeline_33;

export type DataPipeline_32_2 = DataPipeline_7;

export type DataPipeline_32_1 = DataPipeline_6;

export type DataPipeline_32_0 = DataPipeline_5;

export type DataPipeline_32 =
  DataPipeline_32_0 |
  DataPipeline_32_1 |
  DataPipeline_32_2 |
  DataPipeline_32_3 |
  DataPipeline_32_4 |
  DataPipeline_32_5;

export type DataPipeline_31 = number;

export type DataPipeline_30Timeout = DataPipeline_31;

export type DataPipeline_30Retries = DataPipeline_31;

export type DataPipeline_30AdditionalProperties = DataPipeline_1;

export interface DataPipeline_30 {
  "timeout"?: DataPipeline_30Timeout;
  "retries"?: DataPipeline_30Retries;
}

export type DataPipeline_3Items = DataPipeline_4;

export type DataPipeline_3 = DataPipeline_3Items[];

export type DataPipeline_29_1 = DataPipeline_5;

export type DataPipeline_29_0 = DataPipeline_30;

export type DataPipeline_29 =
  DataPipeline_29_0 |
  DataPipeline_29_1;

export type DataPipeline_28OutputType = DataPipeline_40;

export type DataPipeline_28Name = DataPipeline_9;

export type DataPipeline_28Metrics = DataPipeline_38;

export type DataPipeline_28InputTypes = DataPipeline_32;

export type DataPipeline_28Config = DataPipeline_29;

export type DataPipeline_28AdditionalProperties = DataPipeline_1;

export interface DataPipeline_28 {
  "name": DataPipeline_28Name;
  "inputTypes": DataPipeline_28InputTypes;
  "outputType": DataPipeline_28OutputType;
  "config"?: DataPipeline_28Config;
  "metrics"?: DataPipeline_28Metrics;
}

export type DataPipeline_27Items = DataPipeline_28;

export type DataPipeline_27 = DataPipeline_27Items[];

export type DataPipeline_26 = number;

export type DataPipeline_25_2 = DataPipeline_26;

export type DataPipeline_25_1 = DataPipeline_26;

export type DataPipeline_25_0 = DataPipeline_26;

export type DataPipeline_25Items = DataPipeline_1;

export type DataPipeline_25 = [DataPipeline_25_0, DataPipeline_25_1, DataPipeline_25_2, ...DataPipeline_25Items[]];

export type DataPipeline_24_5 = DataPipeline_12;

export type DataPipeline_24_4 = DataPipeline_9;

export type DataPipeline_24_3 = DataPipeline_25;

export type DataPipeline_24_2 = DataPipeline_7;

export type DataPipeline_24_1 = DataPipeline_6;

export type DataPipeline_24_0 = DataPipeline_5;

export type DataPipeline_24 =
  DataPipeline_24_0 |
  DataPipeline_24_1 |
  DataPipeline_24_2 |
  DataPipeline_24_3 |
  DataPipeline_24_4 |
  DataPipeline_24_5;

export type DataPipeline_23Items = DataPipeline_9;

export type DataPipeline_23 = DataPipeline_23Items[];

export type DataPipeline_22_2 = DataPipeline_12;

export type DataPipeline_22_1 = DataPipeline_12;

export type DataPipeline_22_0 = DataPipeline_12;

export type DataPipeline_22Items = DataPipeline_12;

export type DataPipeline_22 = [DataPipeline_22_0, DataPipeline_22_1, DataPipeline_22_2, ...DataPipeline_22Items[]];

export type DataPipeline_21_5 = DataPipeline_12;

export type DataPipeline_21_4 = DataPipeline_9;

export type DataPipeline_21_3 = DataPipeline_22;

export type DataPipeline_21_2 = DataPipeline_7;

export type DataPipeline_21_1 = DataPipeline_6;

export type DataPipeline_21_0 = DataPipeline_5;

export type DataPipeline_21 =
  DataPipeline_21_0 |
  DataPipeline_21_1 |
  DataPipeline_21_2 |
  DataPipeline_21_3 |
  DataPipeline_21_4 |
  DataPipeline_21_5;

export type DataPipeline_20Version = DataPipeline_24;

export type DataPipeline_20Tags = DataPipeline_23;

export type DataPipeline_20Id = DataPipeline_9;

export type DataPipeline_20Coordinates = DataPipeline_21;

export type DataPipeline_20AdditionalProperties = DataPipeline_1;

export interface DataPipeline_20 {
  "id": DataPipeline_20Id;
  "version": DataPipeline_20Version;
  "coordinates": DataPipeline_20Coordinates;
  "tags"?: DataPipeline_20Tags;
}

export type DataPipeline_2 = unknown;

export type DataPipeline_19_1 = DataPipeline_5;

export type DataPipeline_19_0 = DataPipeline_9;

export type DataPipeline_19 =
  DataPipeline_19_0 |
  DataPipeline_19_1;

export type DataPipeline_18_2 = DataPipeline_11;

export type DataPipeline_18_1 = DataPipeline_11;

export type DataPipeline_18_0 = DataPipeline_11;

export type DataPipeline_18Items = DataPipeline_1;

export type DataPipeline_18 = [DataPipeline_18_0, DataPipeline_18_1, DataPipeline_18_2, ...DataPipeline_18Items[]];

export type DataPipeline_17_5 = DataPipeline_12;

export type DataPipeline_17_4 = DataPipeline_9;

export type DataPipeline_17_3 = DataPipeline_18;

export type DataPipeline_17_2 = DataPipeline_7;

export type DataPipeline_17_1 = DataPipeline_6;

export type DataPipeline_17_0 = DataPipeline_5;

export type DataPipeline_17 =
  DataPipeline_17_0 |
  DataPipeline_17_1 |
  DataPipeline_17_2 |
  DataPipeline_17_3 |
  DataPipeline_17_4 |
  DataPipeline_17_5;

export type DataPipeline_16_1 = DataPipeline_9;

export type DataPipeline_16_0 = DataPipeline_9;

export type DataPipeline_16Items = DataPipeline_9;

export type DataPipeline_16 = [DataPipeline_16_0, DataPipeline_16_1, ...DataPipeline_16Items[]];

export type DataPipeline_15_5 = DataPipeline_12;

export type DataPipeline_15_4 = DataPipeline_9;

export type DataPipeline_15_3 = DataPipeline_16;

export type DataPipeline_15_2 = DataPipeline_7;

export type DataPipeline_15_1 = DataPipeline_6;

export type DataPipeline_15_0 = DataPipeline_5;

export type DataPipeline_15 =
  DataPipeline_15_0 |
  DataPipeline_15_1 |
  DataPipeline_15_2 |
  DataPipeline_15_3 |
  DataPipeline_15_4 |
  DataPipeline_15_5;

export type DataPipeline_14Items = DataPipeline_15;

export type DataPipeline_14 = DataPipeline_14Items[];

export type DataPipeline_13ModifiedAt = DataPipeline_19;

export type DataPipeline_13Flags = DataPipeline_17;

export type DataPipeline_13CreatedAt = DataPipeline_9;

export type DataPipeline_13Authors = DataPipeline_14;

export type DataPipeline_13AdditionalProperties = DataPipeline_1;

export interface DataPipeline_13 {
  "createdAt"?: DataPipeline_13CreatedAt;
  "modifiedAt"?: DataPipeline_13ModifiedAt;
  "authors"?: DataPipeline_13Authors;
  "flags"?: DataPipeline_13Flags;
}

export type DataPipeline_12 = number;

export type DataPipeline_11 = boolean;

export type DataPipeline_10Weight = DataPipeline_12;

export type DataPipeline_10Bidirectional = DataPipeline_11;

export type DataPipeline_10AdditionalProperties = DataPipeline_1;

export interface DataPipeline_10 {
  "weight": DataPipeline_10Weight;
  "bidirectional"?: DataPipeline_10Bidirectional;
}

export type DataPipeline_1 = never;

export type DataPipeline_0Stages = DataPipeline_27;

export type DataPipeline_0Pipeline = DataPipeline_20;

export type DataPipeline_0Metadata = DataPipeline_13;

export type DataPipeline_0Connections = DataPipeline_3;

export type DataPipeline_0AdditionalProperties = DataPipeline_1;

export interface _DataPipeline_0 {
  "pipeline": DataPipeline_0Pipeline;
  "stages": DataPipeline_0Stages;
  "connections": DataPipeline_0Connections;
  "metadata"?: DataPipeline_0Metadata;
}

export type DataPipeline = DataPipeline_0;
