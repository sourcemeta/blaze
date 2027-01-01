import { _TreeNode_0 } from "./expected";


// Valid: minimal node with just name
const leaf: _TreeNode_0 = {
  name: "leaf"
};

// Valid: node with children
const parent: _TreeNode_0 = {
  name: "parent",
  children: [
    { name: "child1" },
    { name: "child2" }
  ]
};

// Valid: deeply nested structure
const root: _TreeNode_0 = {
  name: "root",
  children: [
    {
      name: "branch1",
      children: [
        { name: "leaf1" },
        { name: "leaf2" }
      ]
    },
    {
      name: "branch2",
      children: []
    }
  ]
};

// Valid: node with parent reference
const childWithParent: _TreeNode_0 = {
  name: "child",
  parent: { name: "myParent" }
};

// Valid: complex tree with parent references
const complexTree: _TreeNode_0 = {
  name: "root",
  children: [
    {
      name: "child",
      parent: { name: "root" },
      children: [
        { name: "grandchild" }
      ]
    }
  ]
};

// Invalid: missing required name
// @ts-expect-error - name is required
const missingName: _TreeNode_0 = {
  children: []
};

// Invalid: wrong type for name
const wrongNameType: _TreeNode_0 = {
  // @ts-expect-error - name must be string
  name: 123
};

// Invalid: children must be array of _TreeNode_0
const wrongChildrenType: _TreeNode_0 = {
  name: "node",
  // @ts-expect-error - children must be array of _TreeNode_0
  children: "not an array"
};

// Invalid: extra property (additionalProperties: false)
const extraProperty: _TreeNode_0 = {
  name: "node",
  // @ts-expect-error - extra property not allowed
  extra: "not allowed"
};
