export type ApiResponse_0 = _ApiResponse_0;

export type ApiResponse_9_1 = ApiResponse_8;

export type ApiResponse_9_0 = ApiResponse_10;

export type ApiResponse_9 =
  ApiResponse_9_0 |
  ApiResponse_9_1;

export type ApiResponse_8 = null;

export type ApiResponse_7_1 = ApiResponse_8;

export type ApiResponse_7_0 = ApiResponse_6;

export type ApiResponse_7 =
  ApiResponse_7_0 |
  ApiResponse_7_1;

export type ApiResponse_6 = string;

export type ApiResponse_5Start = ApiResponse_6;

export type ApiResponse_5End = ApiResponse_6;

export type ApiResponse_5AdditionalProperties = ApiResponse_1;

export interface ApiResponse_5 {
  "start": ApiResponse_5Start;
  "end": ApiResponse_5End;
}

export type ApiResponse_4Types = ApiResponse_12;

export type ApiResponse_4SortOrder = ApiResponse_11;

export type ApiResponse_4SortBy = ApiResponse_9;

export type ApiResponse_4Search = ApiResponse_7;

export type ApiResponse_4DateRange = ApiResponse_5;

export type ApiResponse_4AdditionalProperties = ApiResponse_1;

export interface ApiResponse_4 {
  "search"?: ApiResponse_4Search;
  "dateRange"?: ApiResponse_4DateRange;
  "types"?: ApiResponse_4Types;
  "sortBy"?: ApiResponse_4SortBy;
  "sortOrder"?: ApiResponse_4SortOrder;
}

export type ApiResponse_34 = "success" | "error" | "pending";

export type ApiResponse_33SuggestedAlternative = ApiResponse_7;

export type ApiResponse_33Message = ApiResponse_6;

export type ApiResponse_33Field = ApiResponse_6;

export type ApiResponse_33AdditionalProperties = ApiResponse_1;

export interface ApiResponse_33 {
  "message": ApiResponse_33Message;
  "field": ApiResponse_33Field;
  "suggestedAlternative"?: ApiResponse_33SuggestedAlternative;
}

export type ApiResponse_32Items = ApiResponse_33;

export type ApiResponse_32 = ApiResponse_32Items[];

export type ApiResponse_31Version = ApiResponse_6;

export type ApiResponse_31Timestamp = ApiResponse_6;

export type ApiResponse_31RequestId = ApiResponse_6;

export type ApiResponse_31DeprecationWarnings = ApiResponse_32;

export type ApiResponse_31AdditionalProperties = ApiResponse_1;

export interface ApiResponse_31 {
  "requestId": ApiResponse_31RequestId;
  "timestamp": ApiResponse_31Timestamp;
  "version"?: ApiResponse_31Version;
  "deprecationWarnings"?: ApiResponse_31DeprecationWarnings;
}

export type ApiResponse_30 = number;

export type ApiResponse_3Pagination = ApiResponse_26;

export type ApiResponse_3Items = ApiResponse_14;

export type ApiResponse_3Filters = ApiResponse_4;

export type ApiResponse_3AdditionalProperties = ApiResponse_1;

export interface ApiResponse_3 {
  "items": ApiResponse_3Items;
  "pagination": ApiResponse_3Pagination;
  "filters"?: ApiResponse_3Filters;
}

export type ApiResponse_29 = number;

export type ApiResponse_28 = number;

export type ApiResponse_27 = boolean;

export type ApiResponse_26TotalPages = ApiResponse_30;

export type ApiResponse_26TotalItems = ApiResponse_30;

export type ApiResponse_26PageSize = ApiResponse_29;

export type ApiResponse_26Page = ApiResponse_28;

export type ApiResponse_26HasPreviousPage = ApiResponse_27;

export type ApiResponse_26HasNextPage = ApiResponse_27;

export type ApiResponse_26AdditionalProperties = ApiResponse_1;

export interface ApiResponse_26 {
  "page": ApiResponse_26Page;
  "pageSize": ApiResponse_26PageSize;
  "totalItems": ApiResponse_26TotalItems;
  "totalPages": ApiResponse_26TotalPages;
  "hasNextPage"?: ApiResponse_26HasNextPage;
  "hasPreviousPage"?: ApiResponse_26HasPreviousPage;
}

export type ApiResponse_25Items = ApiResponse_24;

export type ApiResponse_25 = ApiResponse_25Items[];

export type ApiResponse_24Type = ApiResponse_6;

export type ApiResponse_24Id = ApiResponse_6;

export type ApiResponse_24AdditionalProperties = ApiResponse_1;

export interface ApiResponse_24 {
  "id": ApiResponse_24Id;
  "type": ApiResponse_24Type;
}

export type ApiResponse_23Parent = ApiResponse_24;

export type ApiResponse_23Children = ApiResponse_25;

export type ApiResponse_23AdditionalProperties = ApiResponse_24;

export interface ApiResponse_23 {
  "parent"?: ApiResponse_23Parent;
  "children"?: ApiResponse_23Children;
  [key: string]:
    // As a notable limitation, TypeScript requires index signatures
    // to also include the types of all of its properties, so we must
    // match a superset of what JSON Schema allows
    ApiResponse_23Parent |
    ApiResponse_23Children |
    ApiResponse_23AdditionalProperties |
    undefined;
}

export type ApiResponse_22Items = ApiResponse_6;

export type ApiResponse_22 = ApiResponse_22Items[];

export type ApiResponse_21 = string;

export type ApiResponse_20 = boolean;

export type ApiResponse_19 = number;

export type ApiResponse_18_2 = ApiResponse_20;

export type ApiResponse_18_1 = ApiResponse_19;

export type ApiResponse_18_0 = ApiResponse_6;

export type ApiResponse_18 =
  ApiResponse_18_0 |
  ApiResponse_18_1 |
  ApiResponse_18_2;

export type ApiResponse_17AdditionalProperties = ApiResponse_18;

export type ApiResponse_17 = Record<string, ApiResponse_17AdditionalProperties>;

export type ApiResponse_16UpdatedAt = ApiResponse_7;

export type ApiResponse_16Tags = ApiResponse_22;

export type ApiResponse_16Name = ApiResponse_21;

export type ApiResponse_16Metadata = ApiResponse_17;

export type ApiResponse_16Description = ApiResponse_7;

export type ApiResponse_16CreatedAt = ApiResponse_6;

export type ApiResponse_16AdditionalProperties = ApiResponse_1;

export interface ApiResponse_16 {
  "name": ApiResponse_16Name;
  "description"?: ApiResponse_16Description;
  "createdAt": ApiResponse_16CreatedAt;
  "updatedAt"?: ApiResponse_16UpdatedAt;
  "tags"?: ApiResponse_16Tags;
  "metadata"?: ApiResponse_16Metadata;
}

export type ApiResponse_15Type = ApiResponse_13;

export type ApiResponse_15Relationships = ApiResponse_23;

export type ApiResponse_15Id = ApiResponse_6;

export type ApiResponse_15Attributes = ApiResponse_16;

export type ApiResponse_15AdditionalProperties = ApiResponse_1;

export interface ApiResponse_15 {
  "id": ApiResponse_15Id;
  "type": ApiResponse_15Type;
  "attributes": ApiResponse_15Attributes;
  "relationships"?: ApiResponse_15Relationships;
}

export type ApiResponse_14Items = ApiResponse_15;

export type ApiResponse_14 = ApiResponse_14Items[];

export type ApiResponse_13 = "user" | "organization" | "resource";

export type ApiResponse_12Items = ApiResponse_13;

export type ApiResponse_12 = ApiResponse_12Items[];

export type ApiResponse_11 = "asc" | "desc";

export type ApiResponse_10 = "name" | "createdAt" | "updatedAt";

export type ApiResponse_1 = never;

export type ApiResponse_0Status = ApiResponse_34;

export type ApiResponse_0Meta = ApiResponse_31;

export type ApiResponse_0ErrorCode = ApiResponse_7;

export type ApiResponse_0Data = ApiResponse_3;

export type ApiResponse_0AdditionalProperties = ApiResponse_1;

export interface _ApiResponse_0 {
  "status": ApiResponse_0Status;
  "errorCode"?: ApiResponse_0ErrorCode;
  "data": ApiResponse_0Data;
  "meta": ApiResponse_0Meta;
}

export type ApiResponse = ApiResponse_0;
