# CIPA - Elderly Care Monitoring System

A comprehensive patient monitoring and care coordination system with role-based access for doctors and caregivers.

## System Features

### 🔐 Role-Based Authentication
- **Doctor Role**: Manage and monitor multiple patients
- **Caregiver Role**: Monitor a single assigned patient with real-time alerts

### 📊 Doctor Dashboard
- Patient list with status indicators (Normal/Warning/Critical)
- Real-time health statistics
- Patient search and filtering
- Quick access to patient details

### 👁️ Caregiver Dashboard
- Real-time patient monitoring
- Temperature, Humidity, and GSR tracking with alerts
- Visual charts for trend analysis
- Report generation (print/download)
- Automatic alert thresholds:
  - **Normal**: Temp ≤37°C AND GSR ≥350Ω
  - **Warning**: Temp 37-37.5°C OR GSR 300-350Ω
  - **Critical**: Temp >37.5°C AND GSR <300Ω

## User Flow

1. **Register** (`register.html`) - Create patient account
2. **Login** (`login.html`) - Select role (Doctor/Caregiver) and authenticate
3. **Dashboard** - Access role-specific dashboard
   - Doctor: View all patients
   - Caregiver: Monitor assigned patient

## Demo Credentials

### Doctor Login
- **Username**: `doctor`
- **Password**: `doc123`
- **Managed Patients**: 5 demo patients (P001-P005)

### Caregiver Login
- **Username**: `caregiver`
- **Password**: `care123`
- **Assigned Patient**: John Smith (P001)

## Demo Patient Data

| ID | Name | Age | Status | Caregiver | Condition |
|---|---|---|---|---|---|
| P001 | John Smith | 68 | Normal | Sarah Johnson | Hypertension |
| P002 | Mary Johnson | 75 | Warning | James Wilson | Diabetes & Hypertension |
| P003 | Robert Brown | 72 | Normal | Emma Davis | Heart Disease |
| P004 | Patricia Miller | 80 | Critical | Michael Garcia | Severe Hypertension |
| P005 | Charles White | 65 | Normal | Lisa Anderson | Medication Management |

## File Structure

```
/workspaces/T/
├── register.html              # Patient registration page
├── login.html                 # Role-based login page
├── doctor-dashboard.html      # Doctor's multi-patient dashboard
├── caregiver-dashboard.html   # Caregiver's single-patient monitor
├── dashboard.html             # Original unified dashboard (legacy)
├── init-demo-data.js          # Demo data initialization
└── README.md                  # This file
```

## Technologies Used

- **Frontend**: HTML5, CSS3, JavaScript (Vanilla)
- **State Management**: localStorage (session & patient data)
- **Visualization**: Chart.js
- **Real-time Updates**: Demo data simulation (10-second intervals)

## Getting Started

### Option 1: Run with npm
```bash
npm install
npm run dev
```

### Option 2: Open in Browser
1. Start a simple HTTP server:
   ```bash
   python3 -m http.server 8000
   ```
2. Navigate to: `http://localhost:8000/register.html`

## Testing the System

1. **Patient Registration**:
   - Go to `register.html`
   - Fill in patient details
   - Click Register
   - Note the generated Patient ID

2. **Doctor Login**:
   - Go to `login.html`
   - Select "Doctor" role
   - Login with: `doctor` / `doc123`
   - View all 5 demo patients

3. **Caregiver Login**:
   - Go to `login.html`
   - Select "Caregiver" role
   - Login with: `caregiver` / `care123`
   - Monitor John Smith (P001) real-time metrics

4. **Patient Registration to Dashboard Flow**:
   - Register new patient → Redirected to login → Select role → Dashboard access

## Key Features Implemented

✅ Separate login for Doctor and Caregiver  
✅ Role-based dashboard redirection  
✅ Doctor: Multi-patient management view  
✅ Caregiver: Real-time single patient monitoring  
✅ Patient status indicators with color coding  
✅ Real-time metrics with alert thresholds  
✅ Chart visualization for trends  
✅ Report generation (print/download)  
✅ Session management with localStorage  
✅ Demo data initialization  

## Browser Support

- Chrome/Chromium (recommended)
- Firefox
- Safari
- Edge

## Notes

- All data is stored in browser localStorage (cleared on cache clear)
- Demo data initializes on first login
- Real-time updates: Caregiver dashboard simulates new readings every 10 seconds
- For production: Replace localStorage with backend API calls

---

**Version**: 1.0  
**Last Updated**: 2024