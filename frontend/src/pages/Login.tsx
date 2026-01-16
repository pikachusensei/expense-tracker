import { useState } from "react";
import { useNavigate } from "react-router-dom";
import axios from "axios";

export default function Login() {
  const [email, setEmail] = useState("");
  const navigate = useNavigate();

  const handleLogin = async () => {
    if (!email) {
      alert("Enter email");
      return;
    }

    try {
      const res = await axios.get(
        "http://localhost:8080/users/by-email",
        { params: { email } }
      );

      const user = res.data;

      localStorage.setItem("user", JSON.stringify(user));

      navigate("/dashboard");
    } catch (err: any) {
      alert(err.response?.data || "Login failed");
    }
  };

  return (
    <div className="flex h-screen items-center justify-center">
      <div className="border p-6 w-80 rounded">
        <h2 className="text-xl mb-4">Login</h2>

        <input
          className="border p-2 w-full mb-4"
          placeholder="Email"
          value={email}
          onChange={(e) => setEmail(e.target.value)}
        />

        <button
          onClick={handleLogin}
          className="bg-green-600 text-white w-full py-2"
        >
          Login
        </button>
      </div>
    </div>
  );
}
