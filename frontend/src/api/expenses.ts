import { api } from "./client";

export const addExpense = (
  expenseId: number,
  groupId: number,
  paidBy: number,
  amount: number
) =>
  api.post("/expenses", {
    expense_id: expenseId,
    group_id: groupId,
    paid_by: paidBy,
    amount,
  });

export const settle = (
  from: number,
  to: number,
  amount: number,
  groupId: number
) =>
  api.post("/settle", {
    from_user: from,
    to_user: to,
    amount,
    group_id: groupId,
  });
