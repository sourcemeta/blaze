export type Response_0 = _Response_0;

export type Response_6Version = Response_4;

export type Response_6Timestamp = Response_5;

export type Response_6AdditionalProperties = Response_1;

export interface Response_6 {
  "timestamp"?: Response_6Timestamp;
  "version"?: Response_6Version;
}

export type Response_5 = string;

export type Response_4 = number;

export type Response_3Name = Response_5;

export type Response_3Id = Response_4;

export type Response_3AdditionalProperties = Response_1;

export interface Response_3 {
  "id": Response_3Id;
  "name": Response_3Name;
}

export type Response_1 = never;

export type Response_0Meta = Response_6;

export type Response_0Data = Response_3;

export type Response_0AdditionalProperties = Response_1;

export interface _Response_0 {
  "data": Response_0Data;
  "meta": Response_0Meta;
}

export type Response = Response_0;
