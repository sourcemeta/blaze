export type SocialPlatform_0 = _SocialPlatform_0;

export type SocialPlatform_9_1 = SocialPlatform_11;

export type SocialPlatform_9_0 = SocialPlatform_10;

export type SocialPlatform_9 =
  SocialPlatform_9_0 |
  SocialPlatform_9_1;

export type SocialPlatform_8 = string;

export type SocialPlatform_7Location = SocialPlatform_9;

export type SocialPlatform_7Bio = SocialPlatform_9;

export type SocialPlatform_7Avatar = SocialPlatform_8;

export type SocialPlatform_7AdditionalProperties = SocialPlatform_1;

export interface SocialPlatform_7 {
  "bio"?: SocialPlatform_7Bio;
  "avatar"?: SocialPlatform_7Avatar;
  "location"?: SocialPlatform_7Location;
}

export type SocialPlatform_6 = string;

export type SocialPlatform_5 = string;

export type SocialPlatform_4Username = SocialPlatform_10;

export type SocialPlatform_4Profile = SocialPlatform_7;

export type SocialPlatform_4Id = SocialPlatform_6;

export type SocialPlatform_4Email = SocialPlatform_5;

export type SocialPlatform_4AdditionalProperties = SocialPlatform_1;

export interface SocialPlatform_4 {
  "id": SocialPlatform_4Id;
  "username": SocialPlatform_4Username;
  "email": SocialPlatform_4Email;
  "profile"?: SocialPlatform_4Profile;
}

export type SocialPlatform_3Items = SocialPlatform_4;

export type SocialPlatform_3 = SocialPlatform_3Items[];

export type SocialPlatform_22 = "light" | "dark" | "system";

export type SocialPlatform_21ShowEmail = SocialPlatform_20;

export type SocialPlatform_21ProfileVisible = SocialPlatform_20;

export type SocialPlatform_21AdditionalProperties = SocialPlatform_1;

export interface SocialPlatform_21 {
  "profileVisible"?: SocialPlatform_21ProfileVisible;
  "showEmail"?: SocialPlatform_21ShowEmail;
}

export type SocialPlatform_20 = boolean;

export type SocialPlatform_19Sms = SocialPlatform_20;

export type SocialPlatform_19Push = SocialPlatform_20;

export type SocialPlatform_19Email = SocialPlatform_20;

export type SocialPlatform_19AdditionalProperties = SocialPlatform_1;

export interface SocialPlatform_19 {
  "email"?: SocialPlatform_19Email;
  "push"?: SocialPlatform_19Push;
  "sms"?: SocialPlatform_19Sms;
}

export type SocialPlatform_18Theme = SocialPlatform_22;

export type SocialPlatform_18Privacy = SocialPlatform_21;

export type SocialPlatform_18Notifications = SocialPlatform_19;

export type SocialPlatform_18AdditionalProperties = SocialPlatform_1;

export interface SocialPlatform_18 {
  "theme"?: SocialPlatform_18Theme;
  "notifications"?: SocialPlatform_18Notifications;
  "privacy"?: SocialPlatform_18Privacy;
}

export type SocialPlatform_17Items = SocialPlatform_13;

export type SocialPlatform_17 = SocialPlatform_17Items[];

export type SocialPlatform_16Slug = SocialPlatform_10;

export type SocialPlatform_16Name = SocialPlatform_10;

export type SocialPlatform_16AdditionalProperties = SocialPlatform_1;

export interface SocialPlatform_16 {
  "name": SocialPlatform_16Name;
  "slug"?: SocialPlatform_16Slug;
}

export type SocialPlatform_15Items = SocialPlatform_16;

export type SocialPlatform_15 = SocialPlatform_15Items[];

export type SocialPlatform_14 = "draft" | "published" | "archived";

export type SocialPlatform_13Title = SocialPlatform_10;

export type SocialPlatform_13Tags = SocialPlatform_15;

export type SocialPlatform_13Status = SocialPlatform_14;

export type SocialPlatform_13Id = SocialPlatform_6;

export type SocialPlatform_13Content = SocialPlatform_10;

export type SocialPlatform_13Author = SocialPlatform_4;

export type SocialPlatform_13AdditionalProperties = SocialPlatform_1;

export interface SocialPlatform_13 {
  "id": SocialPlatform_13Id;
  "title": SocialPlatform_13Title;
  "content"?: SocialPlatform_13Content;
  "author": SocialPlatform_13Author;
  "tags"?: SocialPlatform_13Tags;
  "status"?: SocialPlatform_13Status;
}

export type SocialPlatform_12_1 = SocialPlatform_11;

export type SocialPlatform_12_0 = SocialPlatform_13;

export type SocialPlatform_12 =
  SocialPlatform_12_0 |
  SocialPlatform_12_1;

export type SocialPlatform_11 = null;

export type SocialPlatform_10 = string;

export type SocialPlatform_1 = never;

export type SocialPlatform_0User = SocialPlatform_4;

export type SocialPlatform_0Settings = SocialPlatform_18;

export type SocialPlatform_0Posts = SocialPlatform_17;

export type SocialPlatform_0PinnedPost = SocialPlatform_12;

export type SocialPlatform_0Followers = SocialPlatform_3;

export type SocialPlatform_0AdditionalProperties = SocialPlatform_1;

export interface _SocialPlatform_0 {
  "user": SocialPlatform_0User;
  "posts": SocialPlatform_0Posts;
  "settings": SocialPlatform_0Settings;
  "followers"?: SocialPlatform_0Followers;
  "pinnedPost"?: SocialPlatform_0PinnedPost;
}

export type SocialPlatform = SocialPlatform_0;
