export type DocSystem_0 = _DocSystem_0;

export type DocSystem_9 = "admin" | "editor" | "viewer" | "guest";

export type DocSystem_8 = string;

export type DocSystem_7 = null;

export type DocSystem_6 = string;

export type DocSystem_5_1 = DocSystem_7;

export type DocSystem_5_0 = DocSystem_6;

export type DocSystem_5 =
  DocSystem_5_0 |
  DocSystem_5_1;

export type DocSystem_4Role = DocSystem_9;

export type DocSystem_4Id = DocSystem_8;

export type DocSystem_4Email = DocSystem_6;

export type DocSystem_4DisplayName = DocSystem_5;

export type DocSystem_4AdditionalProperties = DocSystem_1;

export interface DocSystem_4 {
  "id": DocSystem_4Id;
  "email": DocSystem_4Email;
  "displayName"?: DocSystem_4DisplayName;
  "role"?: DocSystem_4Role;
}

export type DocSystem_30 = "parent" | "child" | "sibling" | "reference";

export type DocSystem_3Title = DocSystem_6;

export type DocSystem_3Tags = DocSystem_16;

export type DocSystem_3Reviewers = DocSystem_15;

export type DocSystem_3Metadata = DocSystem_12;

export type DocSystem_3Id = DocSystem_8;

export type DocSystem_3Content = DocSystem_10;

export type DocSystem_3Author = DocSystem_4;

export type DocSystem_3AdditionalProperties = DocSystem_1;

export interface DocSystem_3 {
  "id": DocSystem_3Id;
  "title": DocSystem_3Title;
  "content": DocSystem_3Content;
  "author": DocSystem_3Author;
  "reviewers"?: DocSystem_3Reviewers;
  "tags"?: DocSystem_3Tags;
  "metadata"?: DocSystem_3Metadata;
}

export type DocSystem_29Title = DocSystem_5;

export type DocSystem_29Relationship = DocSystem_30;

export type DocSystem_29Id = DocSystem_8;

export type DocSystem_29AdditionalProperties = DocSystem_1;

export interface DocSystem_29 {
  "id": DocSystem_29Id;
  "relationship": DocSystem_29Relationship;
  "title"?: DocSystem_29Title;
}

export type DocSystem_28Items = DocSystem_29;

export type DocSystem_28 = DocSystem_28Items[];

export type DocSystem_27 = boolean;

export type DocSystem_26_1 = DocSystem_7;

export type DocSystem_26_0 = DocSystem_13;

export type DocSystem_26 =
  DocSystem_26_0 |
  DocSystem_26_1;

export type DocSystem_25Readers = DocSystem_15;

export type DocSystem_25Owner = DocSystem_4;

export type DocSystem_25IsPublic = DocSystem_27;

export type DocSystem_25ExpiresAt = DocSystem_26;

export type DocSystem_25Editors = DocSystem_15;

export type DocSystem_25AdditionalProperties = DocSystem_1;

export interface DocSystem_25 {
  "owner": DocSystem_25Owner;
  "readers": DocSystem_25Readers;
  "editors": DocSystem_25Editors;
  "isPublic"?: DocSystem_25IsPublic;
  "expiresAt"?: DocSystem_25ExpiresAt;
}

export type DocSystem_24 = number;

export type DocSystem_23_2 = DocSystem_7;

export type DocSystem_23_1 = DocSystem_24;

export type DocSystem_23_0 = DocSystem_6;

export type DocSystem_23 =
  DocSystem_23_0 |
  DocSystem_23_1 |
  DocSystem_23_2;

export type DocSystem_22OldValue = DocSystem_23;

export type DocSystem_22NewValue = DocSystem_23;

export type DocSystem_22Field = DocSystem_6;

export type DocSystem_22AdditionalProperties = DocSystem_1;

export interface DocSystem_22 {
  "field"?: DocSystem_22Field;
  "oldValue"?: DocSystem_22OldValue;
  "newValue"?: DocSystem_22NewValue;
}

export type DocSystem_21_1 = DocSystem_7;

export type DocSystem_21_0 = DocSystem_22;

export type DocSystem_21 =
  DocSystem_21_0 |
  DocSystem_21_1;

export type DocSystem_20 = "created" | "updated" | "deleted" | "restored" | "shared";

export type DocSystem_19Timestamp = DocSystem_13;

export type DocSystem_19Details = DocSystem_21;

export type DocSystem_19Actor = DocSystem_4;

export type DocSystem_19Action = DocSystem_20;

export type DocSystem_19AdditionalProperties = DocSystem_1;

export interface DocSystem_19 {
  "action": DocSystem_19Action;
  "actor": DocSystem_19Actor;
  "timestamp": DocSystem_19Timestamp;
  "details"?: DocSystem_19Details;
}

export type DocSystem_18Items = DocSystem_19;

export type DocSystem_18 = DocSystem_18Items[];

export type DocSystem_17Name = DocSystem_6;

export type DocSystem_17Color = DocSystem_5;

export type DocSystem_17AdditionalProperties = DocSystem_1;

export interface DocSystem_17 {
  "name": DocSystem_17Name;
  "color"?: DocSystem_17Color;
}

export type DocSystem_16Items = DocSystem_17;

export type DocSystem_16 = DocSystem_16Items[];

export type DocSystem_15Items = DocSystem_4;

export type DocSystem_15 = DocSystem_15Items[];

export type DocSystem_14 = number;

export type DocSystem_13Unix = DocSystem_14;

export type DocSystem_13Timezone = DocSystem_5;

export type DocSystem_13Iso = DocSystem_6;

export type DocSystem_13AdditionalProperties = DocSystem_1;

export interface DocSystem_13 {
  "unix": DocSystem_13Unix;
  "iso": DocSystem_13Iso;
  "timezone"?: DocSystem_13Timezone;
}

export type DocSystem_12Version = DocSystem_14;

export type DocSystem_12UpdatedAt = DocSystem_13;

export type DocSystem_12CreatedAt = DocSystem_13;

export type DocSystem_12AdditionalProperties = DocSystem_1;

export interface DocSystem_12 {
  "createdAt"?: DocSystem_12CreatedAt;
  "updatedAt"?: DocSystem_12UpdatedAt;
  "version"?: DocSystem_12Version;
}

export type DocSystem_11 = "markdown" | "html" | "plaintext";

export type DocSystem_10Summary = DocSystem_5;

export type DocSystem_10Format = DocSystem_11;

export type DocSystem_10Body = DocSystem_6;

export type DocSystem_10AdditionalProperties = DocSystem_1;

export interface DocSystem_10 {
  "format": DocSystem_10Format;
  "body": DocSystem_10Body;
  "summary"?: DocSystem_10Summary;
}

export type DocSystem_1 = never;

export type DocSystem_0RelatedDocuments = DocSystem_28;

export type DocSystem_0Permissions = DocSystem_25;

export type DocSystem_0History = DocSystem_18;

export type DocSystem_0Document = DocSystem_3;

export type DocSystem_0AdditionalProperties = DocSystem_1;

export interface _DocSystem_0 {
  "document": DocSystem_0Document;
  "permissions": DocSystem_0Permissions;
  "history": DocSystem_0History;
  "relatedDocuments"?: DocSystem_0RelatedDocuments;
}

export type DocSystem = DocSystem_0;
