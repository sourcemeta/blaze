export type Record_0 = _Record_0;

export type Record_9Suffix = Record_10;

export type Record_9RawValue = Record_5;

export type Record_9Prefix = Record_10;

export type Record_9MiddleName = Record_10;

export type Record_9GivenName = Record_5;

export type Record_9FamilyName = Record_5;

export type Record_9AdditionalProperties = Record_1;

export interface Record_9 {
  "rawValue"?: Record_9RawValue;
  "givenName": Record_9GivenName;
  "middleName"?: Record_9MiddleName;
  "familyName": Record_9FamilyName;
  "suffix"?: Record_9Suffix;
  "prefix"?: Record_9Prefix;
}

export type Record_8Locations = Record_12;

export type Record_8FullName = Record_9;

export type Record_8Classification = Record_5;

export type Record_8Category = Record_5;

export type Record_8BirthDate = Record_3;

export type Record_8AdditionalProperties = Record_1;

export interface Record_8 {
  "fullName": Record_8FullName;
  "birthDate": Record_8BirthDate;
  "category"?: Record_8Category;
  "classification"?: Record_8Classification;
  "locations": Record_8Locations;
}

export type Record_7 = number;

export type Record_6 = number;

export type Record_5 = string;

export type Record_4 = number;

export type Record_3Year = Record_7;

export type Record_3RawValue = Record_5;

export type Record_3Month = Record_6;

export type Record_3IsoFormat = Record_5;

export type Record_3Day = Record_4;

export type Record_3AdditionalProperties = Record_1;

export interface Record_3 {
  "rawValue": Record_3RawValue;
  "year": Record_3Year;
  "month": Record_3Month;
  "day": Record_3Day;
  "isoFormat"?: Record_3IsoFormat;
}

export type Record_18StateCode = Record_5;

export type Record_18AreaCode = Record_5;

export type Record_18AdditionalProperties = Record_1;

export interface Record_18 {
  "stateCode"?: Record_18StateCode;
  "areaCode"?: Record_18AreaCode;
}

export type Record_17_1 = Record_11;

export type Record_17_0 = Record_3;

export type Record_17 =
  Record_17_0 |
  Record_17_1;

export type Record_16OriginId = Record_5;

export type Record_16Origin = Record_5;

export type Record_16AdditionalProperties = Record_1;

export interface Record_16 {
  "origin"?: Record_16Origin;
  "originId"?: Record_16OriginId;
}

export type Record_15SubCategory = Record_5;

export type Record_15Severity = Record_5;

export type Record_15SequenceNumber = Record_5;

export type Record_15ResolvedAt = Record_17;

export type Record_15Resolution = Record_10;

export type Record_15Remarks = Record_10;

export type Record_15Outcome = Record_5;

export type Record_15OccurredAt = Record_3;

export type Record_15Meta = Record_16;

export type Record_15ItemId = Record_5;

export type Record_15Description = Record_5;

export type Record_15Code = Record_10;

export type Record_15Category = Record_5;

export type Record_15AdditionalProperties = Record_1;

export interface Record_15 {
  "itemId": Record_15ItemId;
  "sequenceNumber": Record_15SequenceNumber;
  "description": Record_15Description;
  "code"?: Record_15Code;
  "occurredAt": Record_15OccurredAt;
  "severity": Record_15Severity;
  "resolution"?: Record_15Resolution;
  "resolvedAt"?: Record_15ResolvedAt;
  "outcome"?: Record_15Outcome;
  "remarks"?: Record_15Remarks;
  "category"?: Record_15Category;
  "subCategory"?: Record_15SubCategory;
  "meta"?: Record_15Meta;
}

export type Record_14Items = Record_15;

export type Record_14 = Record_14Items[];

export type Record_13Region = Record_5;

export type Record_13RawValue = Record_5;

export type Record_13PostalCode = Record_5;

export type Record_13Line2 = Record_10;

export type Record_13Line1 = Record_5;

export type Record_13District = Record_5;

export type Record_13Country = Record_5;

export type Record_13City = Record_5;

export type Record_13AdditionalProperties = Record_1;

export interface Record_13 {
  "rawValue": Record_13RawValue;
  "line1": Record_13Line1;
  "line2"?: Record_13Line2;
  "city": Record_13City;
  "district"?: Record_13District;
  "region": Record_13Region;
  "postalCode": Record_13PostalCode;
  "country": Record_13Country;
}

export type Record_12Items = Record_13;

export type Record_12 = Record_12Items[];

export type Record_11 = null;

export type Record_10_1 = Record_11;

export type Record_10_0 = Record_5;

export type Record_10 =
  Record_10_0 |
  Record_10_1;

export type Record_1 = never;

export type Record_0Region = Record_5;

export type Record_0ReferenceCode = Record_5;

export type Record_0RecordId = Record_5;

export type Record_0OrganizationName = Record_5;

export type Record_0Notes = Record_5;

export type Record_0Meta = Record_16;

export type Record_0LocationInfo = Record_18;

export type Record_0Items = Record_14;

export type Record_0Entity = Record_8;

export type Record_0CreatedAt = Record_3;

export type Record_0AdditionalProperties = Record_1;

export interface _Record_0 {
  "recordId": Record_0RecordId;
  "referenceCode"?: Record_0ReferenceCode;
  "organizationName": Record_0OrganizationName;
  "createdAt"?: Record_0CreatedAt;
  "region": Record_0Region;
  "locationInfo"?: Record_0LocationInfo;
  "entity": Record_0Entity;
  "notes"?: Record_0Notes;
  "items": Record_0Items;
  "meta"?: Record_0Meta;
}

export type Record = Record_0;
