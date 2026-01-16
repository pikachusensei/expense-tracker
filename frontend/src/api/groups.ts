import { api } from "./client";

export const createGroup = (id: number, name: string) =>
  api.post("/groups", { id, name });

export const addUserToGroup = (groupId: number, userId: number) =>
  api.post(`/groups/${groupId}/users`, { user_id: userId });

export const getBalances = (groupId: number) =>
  api.get(`/groups/${groupId}/balances`);
