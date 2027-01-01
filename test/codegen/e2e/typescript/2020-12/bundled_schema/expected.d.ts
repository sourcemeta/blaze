export type ApiResponse_0 = _ApiResponse_0;

export type ApiResponse_7Version = ApiResponse_5;

export type ApiResponse_7Timestamp = ApiResponse_6;

export type ApiResponse_7AdditionalProperties = ApiResponse_1;

export interface ApiResponse_7 {
  "timestamp"?: ApiResponse_7Timestamp;
  "version"?: ApiResponse_7Version;
}

export type ApiResponse_6 = string;

export type ApiResponse_5 = number;

export type ApiResponse_4 = string;

export type ApiResponse_3Name = ApiResponse_6;

export type ApiResponse_3Id = ApiResponse_5;

export type ApiResponse_3Email = ApiResponse_4;

export type ApiResponse_3AdditionalProperties = ApiResponse_1;

export interface ApiResponse_3 {
  "id": ApiResponse_3Id;
  "name": ApiResponse_3Name;
  "email"?: ApiResponse_3Email;
}

export type ApiResponse_1 = never;

export type ApiResponse_0Meta = ApiResponse_7;

export type ApiResponse_0Data = ApiResponse_3;

export type ApiResponse_0AdditionalProperties = ApiResponse_1;

export interface _ApiResponse_0 {
  "data": ApiResponse_0Data;
  "meta": ApiResponse_0Meta;
}

export type ApiResponse = ApiResponse_0;
