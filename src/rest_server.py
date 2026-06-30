from flask import Flask, request, jsonify
from src.repository.orm_flight_repository import OrmFlightRepository
from src.model.flight import Flight
from src.utils.logging_config import setup_logging
from datetime import datetime
from flask_cors import CORS

setup_logging()
app = Flask(__name__)
CORS(app)
flight_repo = OrmFlightRepository()

def flight_to_dict(flight):
    return {
        'id': flight.id,
        'destination': flight.destination,
        'departure_date': str(flight.departure_date),
        'departure_time': str(flight.departure_time),
        'airport': flight.airport,
        'total_seats': flight.total_seats,
        'available_seats': flight.available_seats
    }

@app.route('/flights', methods=['GET'])
def get_all_flights():
    flights = flight_repo.find_all()
    return jsonify([flight_to_dict(f) for f in flights]), 200

@app.route('/flights/<int:flight_id>', methods=['GET'])
def get_flight(flight_id):
    flight = flight_repo.find_by_id(flight_id)
    if not flight:
        return jsonify({'error': 'Flight not found'}), 404
    return jsonify(flight_to_dict(flight)), 200

@app.route('/flights', methods=['POST'])
def create_flight():
    data = request.get_json()
    if not data:
        return jsonify({'error': 'No data provided'}), 400

    required = ['destination', 'departure_datetime', 'airport', 'total_seats']
    for field in required:
        if field not in data:
            return jsonify({'error': f'Missing field: {field}'}), 400

    try:
        dt = datetime.fromisoformat(data['departure_datetime'])
        flight = Flight(
            destination=data['destination'],
            departure_date=dt.date(),
            departure_time=dt.time(),
            airport=data['airport'],
            total_seats=data['total_seats']
        )
        saved = flight_repo.save(flight)
        return jsonify(flight_to_dict(saved)), 201
    except Exception as e:
        return jsonify({'error': str(e)}), 400

@app.route('/flights/<int:flight_id>', methods=['PUT'])
def update_flight(flight_id):
    data = request.get_json()
    if not data:
        return jsonify({'error': 'No data provided'}), 400

    updated = flight_repo.update(flight_id, data)
    if not updated:
        return jsonify({'error': 'Flight not found'}), 404
    return jsonify(flight_to_dict(updated)), 200

@app.route('/flights/<int:flight_id>', methods=['DELETE'])
def delete_flight(flight_id):
    success = flight_repo.delete(flight_id)
    if not success:
        return jsonify({'error': 'Flight not found'}), 404
    return jsonify({'message': f'Flight {flight_id} deleted successfully'}), 200

if __name__ == '__main__':
    app.run(host='127.0.0.1', port=5000, debug=True)