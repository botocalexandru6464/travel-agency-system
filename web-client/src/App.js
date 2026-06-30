import { useState, useEffect } from "react";

const API = "http://127.0.0.1:5000";

function App() {
  const [flights, setFlights] = useState([]);
  const [form, setForm] = useState({
    destination: "", departure_datetime: "", airport: "", total_seats: ""
  });
  const [editingId, setEditingId] = useState(null);
  const [error, setError] = useState("");

  const fetchFlights = async () => {
    const res = await fetch(`${API}/flights`);
    const data = await res.json();
    setFlights(data);
  };

  useEffect(() => {
    fetchFlights();
  }, []);

  const handleSubmit = async () => {
    if (!form.destination || !form.departure_datetime || !form.airport || !form.total_seats) {
      setError("Please fill in all fields.");
      return;
    }
    setError("");

    if (editingId) {
      await fetch(`${API}/flights/${editingId}`, {
        method: "PUT",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ ...form, total_seats: parseInt(form.total_seats) })
      });
      setEditingId(null);
    } else {
      await fetch(`${API}/flights`, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ ...form, total_seats: parseInt(form.total_seats) })
      });
    }

    setForm({ destination: "", departure_datetime: "", airport: "", total_seats: "" });
    fetchFlights();
  };

  const handleEdit = (flight) => {
    setEditingId(flight.id);
    setForm({
      destination: flight.destination,
      departure_datetime: `${flight.departure_date}T${flight.departure_time}`,
      airport: flight.airport,
      total_seats: flight.total_seats
    });
  };

  const handleDelete = async (id) => {
    await fetch(`${API}/flights/${id}`, { method: "DELETE" });
    fetchFlights();
  };

  const handleCancel = () => {
    setEditingId(null);
    setForm({ destination: "", departure_datetime: "", airport: "", total_seats: "" });
    setError("");
  };

  return (
    <div style={{ padding: "30px", fontFamily: "Arial, sans-serif", maxWidth: "900px", margin: "0 auto" }}>
      <h1>Travel Agency - Flight Management</h1>

      <h2>{editingId ? "Edit Flight" : "Add New Flight"}</h2>
      <div style={{ display: "flex", gap: "10px", flexWrap: "wrap", marginBottom: "10px" }}>
        <input placeholder="Destination" value={form.destination}
          onChange={e => setForm({ ...form, destination: e.target.value })} />
        <input type="datetime-local" value={form.departure_datetime}
          onChange={e => setForm({ ...form, departure_datetime: e.target.value })} />
        <input placeholder="Airport" value={form.airport}
          onChange={e => setForm({ ...form, airport: e.target.value })} />
        <input type="number" placeholder="Total Seats" value={form.total_seats}
          onChange={e => setForm({ ...form, total_seats: e.target.value })} />
        <button onClick={handleSubmit}>{editingId ? "Update" : "Add Flight"}</button>
        {editingId && <button onClick={handleCancel}>Cancel</button>}
      </div>
      {error && <p style={{ color: "red" }}>{error}</p>}

      <h2>All Flights</h2>
      <table border="1" cellPadding="8" style={{ width: "100%", borderCollapse: "collapse" }}>
        <thead style={{ background: "#f0f0f0" }}>
          <tr>
            <th>ID</th>
            <th>Destination</th>
            <th>Departure</th>
            <th>Airport</th>
            <th>Total Seats</th>
            <th>Available</th>
            <th>Actions</th>
          </tr>
        </thead>
        <tbody>
          {flights.map(f => (
            <tr key={f.id}>
              <td>{f.id}</td>
              <td>{f.destination}</td>
              <td>{f.departure_date} {f.departure_time}</td>
              <td>{f.airport}</td>
              <td>{f.total_seats}</td>
              <td>{f.available_seats}</td>
              <td>
                <button onClick={() => handleEdit(f)}>Edit</button>
                <button onClick={() => handleDelete(f.id)} style={{ marginLeft: "5px", color: "red" }}>Delete</button>
              </td>
            </tr>
          ))}
        </tbody>
      </table>
    </div>
  );
}

export default App;