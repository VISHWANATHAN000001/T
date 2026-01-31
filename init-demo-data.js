// Initialize demo patient data for testing
function initDemoData() {
    // Check if demo data already exists
    if (!localStorage.getItem('patients')) {
        const demoPatients = [
            {
                id: 'P001',
                name: 'John Smith',
                age: 68,
                caregiver: 'Sarah Johnson',
                status: 'Normal',
                registeredAt: '2024-01-15',
                temperature: 36.8,
                heartRate: 72,
                bloodPressure: '120/80',
                condition: 'Hypertension'
            },
            {
                id: 'P002',
                name: 'Mary Johnson',
                age: 75,
                caregiver: 'James Wilson',
                status: 'Warning',
                registeredAt: '2024-01-10',
                temperature: 37.2,
                heartRate: 88,
                bloodPressure: '135/85',
                condition: 'Diabetes & Hypertension'
            },
            {
                id: 'P003',
                name: 'Robert Brown',
                age: 72,
                caregiver: 'Emma Davis',
                status: 'Normal',
                registeredAt: '2023-12-20',
                temperature: 36.9,
                heartRate: 70,
                bloodPressure: '118/78',
                condition: 'Heart Disease'
            },
            {
                id: 'P004',
                name: 'Patricia Miller',
                age: 80,
                caregiver: 'Michael Garcia',
                status: 'Critical',
                registeredAt: '2023-11-05',
                temperature: 38.1,
                heartRate: 102,
                bloodPressure: '145/92',
                condition: 'Severe Hypertension'
            },
            {
                id: 'P005',
                name: 'Charles White',
                age: 65,
                caregiver: 'Lisa Anderson',
                status: 'Normal',
                registeredAt: '2024-01-08',
                temperature: 36.7,
                heartRate: 68,
                bloodPressure: '122/79',
                condition: 'Medication Management'
            }
        ];

        localStorage.setItem('patients', JSON.stringify(demoPatients));
    }

    // Ensure demo doctor user exists
    if (!localStorage.getItem('demoDoctor')) {
        const demoDoctor = {
            username: 'doctor',
            password: 'doc123',
            role: 'doctor',
            name: 'Dr. Allen Thompson',
            specialization: 'Geriatric Medicine'
        };
        localStorage.setItem('demoDoctor', JSON.stringify(demoDoctor));
    }

    // Ensure demo caregiver user exists
    if (!localStorage.getItem('demoCaregiver')) {
        const demoCaregiver = {
            username: 'caregiver',
            password: 'care123',
            role: 'caregiver',
            name: 'Sarah Johnson',
            patientId: 'P001'
        };
        localStorage.setItem('demoCaregiver', JSON.stringify(demoCaregiver));
    }
}

// Run on page load
if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', initDemoData);
} else {
    initDemoData();
}
