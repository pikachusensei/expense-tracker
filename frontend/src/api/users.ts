import { api } from "./client";

export const registerUser = (id: number, name: string, email: string) =>
  api.post("/users", { id, name, email });
