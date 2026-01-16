import { useParams, useNavigate } from "react-router-dom";
import { useEffect, useState } from "react";
import axios from "axios";

export default function GroupPage() {
  const { id } = useParams();//group id from url
  const navigate = useNavigate();

  const user = JSON.parse(localStorage.getItem("user") || "{}");

  const [emailToAdd, setEmailToAdd] = useState("");
  const [amount, setAmount] = useState("");
  const [balances, setBalances] = useState("");

  useEffect(() => {
    if (!user.id) navigate("/login");
    fetchBalances();
  }, []);

  const fetchBalances = async () => {
    try {
      const res = await axios.get(
        `http://localhost:8080/groups/${groupId}/balances`
      );
      setBalances(res.data);
    } catch {
      setBalances("No balances");
    }
  };

  const addUser = async () => {
    if (!emailToAdd) {
      alert("Enter email");
      return;
    }

    try {

      const userRes = await axios.get(
        `http://localhost:8080/users/by-email`,
        { params: { email: emailToAdd } }
      );

      const userId = userRes.data.id;

      await axios.post(
        `http://localhost:8080/groups/${groupId}/users`,
        { user_id: userId }
      );

      alert("User added to group");
      setEmailToAdd("");
    } catch (err: any) {
      alert(err.response?.data || "Failed to add user");
    }
  };

  const addExpense = async () => {
    if (!amount) {
      alert("Enter amount");
      return;
    }

    try {
      await axios.post("http://localhost:8080/expenses", {
        paid_by: user.id,
        amount: Number(amount),
      });

      alert("Expense added");
      setAmount("");
      fetchBalances();
    } catch (err: any) {
      alert(err.response?.data || "Failed to add expense");
    }
  };

  return (
    <div className="p-8 max-w-xl mx-auto">
      <h1 className="text-2xl mb-4">Group</h1>

      <div className="border p-4 mb-4">
        <input
          className="border p-2 w-full mb-2"
          placeholder="User email to add"
          value={emailToAdd}
          onChange={(e) => setEmailToAdd(e.target.value)}
        />
        <button
          onClick={addUser}
          className="bg-blue-600 text-white w-full py-2"
        >
          Add User
        </button>
      </div>

      <div className="border p-4 mb-4">
        <input
          className="border p-2 w-full mb-2"
          placeholder="Expense amount"
          value={amount}
          onChange={(e) => setAmount(e.target.value)}
        />
        <button
          onClick={addExpense}
          className="bg-green-600 text-white w-full py-2"
        >
          Add Expense (paid by you)
        </button>
      </div>

      <div className="border p-4">
        <h2 className="text-lg mb-2">Balances</h2>
        <pre className="bg-gray-100 p-2 whitespace-pre-wrap">
          {balances}
        </pre>
      </div>
    </div>
  );
}
