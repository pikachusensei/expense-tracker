import { useEffect, useState } from "react";
import { useNavigate } from "react-router-dom";
import axios from "axios";

type Group = {
  id: number;
  name: string;
};

export default function Dashboard() {
  const navigate = useNavigate();
  const user = JSON.parse(localStorage.getItem("user") || "null");

  const [groups, setGroups] = useState<Group[]>([]);
  const [groupName, setGroupName] = useState("");

  // 🔹 Fetch groups of logged-in user
  useEffect(() => {
    if (!user) {
      navigate("/");
      return;
    }

    axios
      .get(`http://localhost:8080/users/${user.id}/groups`)
      .then((res) => {
        if (!res.data) return;

        const parsed: Group[] = res.data
          .split("\n")
          .filter(Boolean)
          .map((line: string) => {
            const [id, name] = line.split(",");
            return {
              id: Number(id),
              name,
            };
          });

        setGroups(parsed);
      })
      .catch(() => {
        setGroups([]);
      });
  }, []);

  // 🔹 Create group (creator auto-added in backend)
  const createGroup = async () => {
    if (!groupName.trim()) {
      alert("Enter group name");
      return;
    }

    const groupId = Date.now();

    try {
      await axios.post("http://localhost:8080/groups", {
        id: groupId,
        name: groupName,
        creator_id: user.id, // 🔥 IMPORTANT
      });

      navigate(`/groups/${groupId}`);
    } catch (err: any) {
      alert(err.response?.data || "Failed to create group");
    }
  };

  const logout = () => {
    localStorage.removeItem("user");
    navigate("/");
  };

  return (
    <div className="p-6">
      <div className="flex justify-between items-center">
        <h2 className="text-2xl font-bold">Dashboard</h2>
        <button
          onClick={logout}
          className="bg-red-600 text-white px-4 py-1 rounded"
        >
          Logout
        </button>
      </div>

      {/* Create group */}
      <div className="mt-6">
        <input
          className="border p-2 mr-2"
          placeholder="Group Name"
          value={groupName}
          onChange={(e) => setGroupName(e.target.value)}
        />
        <button
          onClick={createGroup}
          className="bg-blue-600 text-white px-4 py-2"
        >
          Create Group
        </button>
      </div>

      {/* Groups list */}
      <div className="mt-8">
        <h3 className="text-lg font-semibold">Your Groups</h3>

        {groups.length === 0 && (
          <p className="text-gray-400 mt-2">No groups yet</p>
        )}

        {groups.map((g) => (
          <div
            key={g.id}
            className="cursor-pointer underline mt-2"
            onClick={() => navigate(`/groups/${g.id}`)}
          >
            {g.name}
          </div>
        ))}
      </div>
    </div>
  );
}
