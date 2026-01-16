import { useState } from "react";
import { useNavigate } from "react-router-dom";
import axios from "axios";


export default function Register() {
  const [name, setName] = useState("");
  const [email, setEmail] = useState("");
  const navigate = useNavigate();

  const handleRegister = async () => {
    if (!name || !email) {
      alert("All fields required");
      return;
    }

    try {
      await axios.post("http://localhost:8080/users", {
        name,
        email,
      });

      const users = JSON.parse(localStorage.getItem("users") || "[]");
      users.push({ name, email });
      localStorage.setItem("users", JSON.stringify(users));

      alert("Registered successfully");
      navigate("/login");
    } catch (err: any) {
      alert(err.response?.data || "Registration failed");
    }
  };

  return (
    <div className="flex h-screen items-center justify-center">
      <div className="border p-6 w-80 rounded">
        <h2 className="text-xl mb-4">Register</h2>

        <input
          className="border p-2 w-full mb-2"
          placeholder="Name"
          value={name}
          onChange={(e) => setName(e.target.value)}
        />

        <input
          className="border p-2 w-full mb-4"
          placeholder="Email"
          value={email}
          onChange={(e) => setEmail(e.target.value)}
        />

        <button
          onClick={handleRegister}
          className="bg-blue-600 text-white w-full py-2"
        >
          Register
        </button>

        <p
          className="text-sm text-center mt-3 text-blue-600 cursor-pointer"
          onClick={() => navigate("/login")}
        >
          Already have an account? Login
        </p>
      </div>
    </div>
  );
}
