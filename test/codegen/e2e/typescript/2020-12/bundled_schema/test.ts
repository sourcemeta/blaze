import {
  _ApiResponse_0,
  ApiResponse_3,
  ApiResponse_7,
  ApiResponse_3Name
} from "./expected";


// Valid: full API response with all fields
const fullResponse: _ApiResponse_0 = {
  data: {
    id: 123,
    name: "John Doe",
    email: "john@example.com"
  },
  meta: {
    timestamp: "2024-01-15T10:30:00Z",
    version: 1
  }
};

// Valid: minimal response (required fields only)
const minimalResponse: _ApiResponse_0 = {
  data: {
    id: 1,
    name: "Jane"
  },
  meta: {}
};

// Valid: user object directly
const user: ApiResponse_3 = {
  id: 42,
  name: "Test User"
};

// Valid: user with email
const userWithEmail: ApiResponse_3 = {
  id: 42,
  name: "Test User",
  email: "test@example.com"
};

// Valid: metadata object
const metadata: ApiResponse_7 = {
  timestamp: "2024-01-15",
  version: 2
};

// Valid: email is just a string
const email: ApiResponse_3Name = "user@domain.com";

// Invalid: missing required field 'data'
// @ts-expect-error - data is required
const missingData: _ApiResponse_0 = {
  meta: {}
};

// Invalid: missing required field 'meta'
// @ts-expect-error - meta is required
const missingMeta: _ApiResponse_0 = {
  data: { id: 1, name: "Test" }
};

// Invalid: user missing required 'id'
const userMissingId: _ApiResponse_0 = {
  // @ts-expect-error - id is required on user
  data: {
    name: "Test"
  },
  meta: {}
};

// Invalid: user missing required 'name'
const userMissingName: _ApiResponse_0 = {
  // @ts-expect-error - name is required on user
  data: {
    id: 1
  },
  meta: {}
};

// Invalid: wrong type for user id
const wrongIdType: _ApiResponse_0 = {
  data: {
    // @ts-expect-error - id must be number
    id: "not-a-number",
    name: "Test"
  },
  meta: {}
};

// Invalid: extra property on user (additionalProperties: false)
const extraUserProp: _ApiResponse_0 = {
  data: {
    id: 1,
    name: "Test",
    // @ts-expect-error - extra property not allowed
    extra: "not allowed"
  },
  meta: {}
};
