# Authentication Backend

A Node.js Express backend with user authentication and MongoDB database operations.

## Features
- User Registration
- User Sign In
- JWT Authentication
- Password Hashing with bcryptjs
- MongoDB Integration
- Input Validation

## Setup

1. Install dependencies:
```bash
npm install
```

2. Create a `.env` file based on `.env.example`:
```
PORT=5000
MONGODB_URI=mongodb://localhost:27017/auth_db
JWT_SECRET=your_jwt_secret_key_here
NODE_ENV=development
```

3. Start the server:
```bash
npm start
```

For development with auto-reload:
```bash
npm run dev
```

## API Endpoints

### Register
**POST** `/api/auth/register`
```json
{
  "username": "john_doe",
  "email": "john@example.com",
  "password": "password123"
}
```

### Sign In
**POST** `/api/auth/signin`
```json
{
  "email": "john@example.com",
  "password": "password123"
}
```

### Get Current User
**GET** `/api/auth/me`
- Headers: `Authorization: Bearer <token>`

## Database Schema

### User Model
- `username` (String, unique, required)
- `email` (String, unique, required)
- `password` (String, hashed, required)
- `createdAt` (Date, auto-generated)
