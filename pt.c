#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


#define MAX_PATIENTS     200
#define MAX_DOCTORS      50
#define MAX_APPTS        300
#define MAX_NAME         60
#define MAX_TEXT         100

#define PATIENTS_FILE    "hospital_patients.dat"
#define DOCTORS_FILE     "hospital_doctors.dat"
#define APPTS_FILE       "hospital_appts.dat"


typedef struct {
    int id;
    char name[MAX_NAME];
    int age;
    char gender;         
    char phone[20];
    char blood_group[10];
    char diagnosis[MAX_TEXT];
    int room_number;      
    int admitted_days;
    float bill_amount;
    int is_discharged;    
} Patient;

typedef struct {
    int id;
    char name[MAX_NAME];
    char specialization[MAX_TEXT];
    char phone[20];
    float consultation_fee;
    int available;        
} Doctor;

typedef struct {
    int id;
    int patient_id;
    int doctor_id;
    char date[16];        
    char time_slot[16];   
    char status[20];     



static patient patients[MAX_PATIENTS];
static int patient_count = 0;
static int next_patient_id = 1001;

static Doctor doctors[MAX_DOCTORS];
static int doctor_count = 0;
static int next_doctor_id = 201;

static Appointment appts[MAX_APPTS];
static int appt_count = 0;
static int next_appt_id = 5001;

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {/* discard remaining characters */
    }
}

void read_string(const char *prompt, char *buffer, int max_len) {
    printf("%s", prompt);
    if (fgets(buffer, max_len, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            clear_input_buffer();
        }
    } else {
        buffer[0] = '\0';
    }
}

int read_int(const char *prompt) {
    int val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &val) == 1) {
            clear_input_buffer();
            return val;
        }
        printf("  [!] Invalid number. Please try again.\n");
        clear_input_buffer();
    }
}

float read_float(const char *prompt) {
    float val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%f", &val) == 1) {
            clear_input_buffer();
            return val;
        }
        printf("  [!] Invalid amount. Please try again.\n");
        clear_input_buffer();
    }
}

void to_lowercase(const char *src, char *dest) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}

int contains_case_insensitive(const char *text, const char *query) {
    char t_low[MAX_TEXT], q_low[MAX_TEXT];
    to_lowercase(text, t_low);
    to_lowercase(query, q_low);
    return strstr(t_low, q_low) != NULL;
}

void print_line(char ch, int length) {
    for (int i = 0; i < length; i++) {
        putchar(ch);
    }
    putchar('\n');
}


void save_patients(void) {
    FILE *fp = fopen(PATIENTS_FILE, "wb");
    if (!fp) {
        printf("  [!] Error saving patient records.\n");
        return;
    }
    fwrite(&patient_count, sizeof(int), 1, fp);
    fwrite(&next_patient_id, sizeof(int), 1, fp);
    fwrite(patients, sizeof(Patient), (size_t)patient_count, fp);
    fclose(fp);
}

void load_patients(void) {
    FILE *fp = fopen(PATIENTS_FILE, "rb");
    if (!fp) return;
    if (fread(&patient_count, sizeof(int), 1, fp) == 1 &&
        fread(&next_patient_id, sizeof(int), 1, fp) == 1) {
        if (patient_count > MAX_PATIENTS) patient_count = MAX_PATIENTS;
        fread(patients, sizeof(Patient), (size_t)patient_count, fp);
    }
    fclose(fp);
}

void save_doctors(void) {
    FILE *fp = fopen(DOCTORS_FILE, "wb");
    if (!fp) {
        printf("  [!] Error saving doctor records.\n");
        return;
    }
    fwrite(&doctor_count, sizeof(int), 1, fp);
    fwrite(&next_doctor_id, sizeof(int), 1, fp);
    fwrite(doctors, sizeof(Doctor), (size_t)doctor_count, fp);
    fclose(fp);
}

void load_doctors(void) {
    FILE *fp = fopen(DOCTORS_FILE, "rb");
    if (!fp) return;
    if (fread(&doctor_count, sizeof(int), 1, fp) == 1 &&
        fread(&next_doctor_id, sizeof(int), 1, fp) == 1) {
        if (doctor_count > MAX_DOCTORS) doctor_count = MAX_DOCTORS;
        fread(doctors, sizeof(Doctor), (size_t)doctor_count, fp);
    }
    fclose(fp);
}

void save_appts(void) {
    FILE *fp = fopen(APPTS_FILE, "wb");
    if (!fp) {
        printf("  [!] Error saving appointments.\n");
        return;
    }
    fwrite(&appt_count, sizeof(int), 1, fp);
    fwrite(&next_appt_id, sizeof(int), 1, fp);
    fwrite(appts, sizeof(Appointment), (size_t)appt_count, fp);
    fclose(fp);
}

void load_appts(void) {
    FILE *fp = fopen(APPTS_FILE, "rb");
    if (!fp) return;
    if (fread(&appt_count, sizeof(int), 1, fp) == 1 &&
        fread(&next_appt_id, sizeof(int), 1, fp) == 1) {
        if (appt_count > MAX_APPTS) appt_count = MAX_APPTS;
        fread(appts, sizeof(Appointment), (size_t)appt_count, fp);
    }
    fclose(fp);
}

void seed_sample_doctors(void) {
    if (doctor_count > 0) return;

    Doctor d1 = { next_doctor_id++, "Dr. Ananya Rao", "Cardiology", "9845011223", 800.0f, 1 };
    Doctor d2 = { next_doctor_id++, "Dr. Rohan Kulkarni", "Orthopaedics", "9845022334", 650.0f, 1 };
    Doctor d3 = { next_doctor_id++, "Dr. Meera Nair", "General Medicine", "9845033445", 500.0f, 1 };

    doctors[doctor_count++] = d1;
    doctors[doctor_count++] = d2;
    doctors[doctor_count++] = d3;
    save_doctors();
}

void load_all_data(void) {
    load_patients();
    load_doctors();
    load_appts();
    seed_sample_doctors();
}

void save_all_data(void) {
    save_patients();
    save_doctors();
    save_appts();
}


int find_patient_index(int id) {
    for (int i = 0; i < patient_count; i++) {
        if (patients[i].id == id) return i;
    }
    return -1;
}

int find_doctor_index(int id) {
    for (int i = 0; i < doctor_count; i++) {
        if (doctors[i].id == id) return i;
    }
    return -1;
}

int find_appt_index(int id) {
    for (int i = 0; i < appt_count; i++) {
        if (appts[i].id == id) return i;
    }
    return -1;
}


void add_patient(void) {
    if (patient_count >= MAX_PATIENTS) {
        printf("\n  [!] Patient database is full.\n");
        return;
    }

    Patient p;
    memset(&p, 0, sizeof(Patient));
    p.id = next_patient_id++;

    printf("\n--- Register New Patient ---\n");
    read_string("Full Name: ", p.name, MAX_NAME);
    if (strlen(p.name) == 0) {
        printf("  [!] Name cannot be empty. Cancelled.\n");
        return;
    }

    p.age = read_int("Age: ");
    if (p.age <= 0 || p.age > 130) {
        printf("  [!] Enter a realistic age (1-130). Cancelled.\n");
        return;
    }

    char g_buf[10];
    read_string("Gender (M/F/O): ", g_buf, sizeof(g_buf));
    p.gender = (char)toupper((unsigned char)g_buf[0]);
    if (p.gender != 'M' && p.gender != 'F' && p.gender != 'O') {
        p.gender = 'O';
    }

    read_string("Phone Number: ", p.phone, sizeof(p.phone));
    read_string("Blood Group (e.g., O+): ", p.blood_group, sizeof(p.blood_group));
    read_string("Diagnosis / Complaint: ", p.diagnosis, MAX_TEXT);
    p.room_number = read_int("Room Number (0 for Outpatient): ");
    if (p.room_number > 0) {
        p.admitted_days = read_int("Days Admitted so far: ");
    } else {
        p.admitted_days = 0;
    }

    p.bill_amount = 0.0f;
    p.is_discharged = 0;

    patients[patient_count++] = p;
    save_patients();

    printf("\n  [OK] Patient registered successfully! Assigned ID: %d\n", p.id);
}

void print_patient_row(const Patient *p) {
    printf("%-6d %-20s %-4d %-3c %-6s %-6d %-12s Rs. %.2f\n",
           p->id,
           p->name,
           p->age,
           p->gender,
           p->blood_group,
           p->room_number,
           p->is_discharged ? "Discharged" : "Active",
           p->bill_amount);
}

void list_patients(void) {
    if (patient_count == 0) {
        printf("\n  [i] No patients found in the database.\n");
        return;
    }

    printf("\n");
    print_line('=', 86);
    printf("%-6s %-20s %-4s %-3s %-6s %-6s %-12s %s\n",
           "ID", "Name", "Age", "G", "Blood", "Room", "Status", "Bill");
    print_line('-', 86);
    for (int i = 0; i < patient_count; i++) {
        print_patient_row(&patients[i]);
    }
    print_line('=', 86);
    printf("Total Patients: %d\n", patient_count);
}

void search_patient(void) {
    if (patient_count == 0) {
        printf("\n  [i] No patients to search.\n");
        return;
    }

    printf("\n1. Search by Patient ID\n2. Search by Name\n");
    int opt = read_int("Choose search mode: ");

    if (opt == 1) {
        int id = read_int("Enter Patient ID: ");
        int idx = find_patient_index(id);
        if (idx == -1) {
            printf("  [!] Patient ID %d not found.\n", id);
            return;
        }
        Patient *p = &patients[idx];
        printf("\n--- Patient Details ---\n");
        printf("ID           : %d\n", p->id);
        printf("Name         : %s\n", p->name);
        printf("Age / Gender : %d / %c\n", p->age, p->gender);
        printf("Blood Group  : %s\n", p->blood_group);
        printf("Phone        : %s\n", p->phone);
        printf("Diagnosis    : %s\n", p->diagnosis);
        printf("Room Number  : %d (%d days)\n", p->room_number, p->admitted_days);
        printf("Status       : %s\n", p->is_discharged ? "Discharged" : "Active");
        printf("Current Bill : Rs. %.2f\n", p->bill_amount);
    } else if (opt == 2) {
        char query[MAX_NAME];
        read_string("Enter Name or keyword: ", query, sizeof(query));
        int found = 0;
        printf("\n");
        print_line('-', 86);
        for (int i = 0; i < patient_count; i++) {
            if (contains_case_insensitive(patients[i].name, query)) {
                print_patient_row(&patients[i]);
                found++;
            }
        }
        print_line('-', 86);
        if (found == 0) printf("  [i] No matching patients found.\n");
    } else {
        printf("  [!] Invalid option.\n");
    }
}

void update_patient(void) {
    int id = read_int("\nEnter Patient ID to update: ");
    int idx = find_patient_index(id);
    if (idx == -1) {
        printf("  [!] Patient ID %d not found.\n", id);
        return;
    }

    Patient *p = &patients[idx];
    printf("Updating %s (ID: %d)\n", p->name, p->id);
    read_string("New Diagnosis: ", p->diagnosis, MAX_TEXT);
    p->room_number = read_int("New Room Number (0 for Outpatient): ");
    if (p->room_number > 0) {
        p->admitted_days = read_int("Updated Days Admitted: ");
    } else {
        p->admitted_days = 0;
    }
    save_patients();
    printf("  [OK] Patient record updated.\n");
}

void discharge_patient(void) {
    int id = read_int("\nEnter Patient ID to discharge: ");
    int idx = find_patient_index(id);
    if (idx == -1) {
        printf("  [!] Patient ID %d not found.\n", id);
        return;
    }

    patients[idx].is_discharged = 1;
    patients[idx].room_number = 0;
    save_patients();
    printf("  [OK] %s (ID: %d) marked as Discharged.\n", patients[idx].name, id);
}


void add_doctor(void) {
    if (doctor_count >= MAX_DOCTORS) {
        printf("\n  [!] Doctor directory is full.\n");
        return;
    }

    Doctor d;
    memset(&d, 0, sizeof(Doctor));
    d.id = next_doctor_id++;

    printf("\n--- Add New Doctor ---\n");
    read_string("Doctor Name (e.g., Dr. Vikram Singh): ", d.name, MAX_NAME);
    read_string("Specialization: ", d.specialization, MAX_TEXT);
    read_string("Phone Number: ", d.phone, sizeof(d.phone));
    d.consultation_fee = read_float("Consultation Fee (Rs.): ");
    d.available = 1;

    doctors[doctor_count++] = d;
    save_doctors();
    printf("\n  [OK] Doctor added successfully! Assigned ID: %d\n", d.id);
}

void list_doctors(void) {
    if (doctor_count == 0) {
        printf("\n  [i] No doctors in the directory.\n");
        return;
    }

    printf("\n");
    print_line('=', 82);
    printf("%-6s %-22s %-20s %-14s %-10s %s\n",
           "ID", "Name", "Specialization", "Phone", "Fee (Rs.)", "Status");
    print_line('-', 82);
    for (int i = 0; i < doctor_count; i++) {
        printf("%-6d %-22s %-20s %-14s %-10.2f %s\n",
               doctors[i].id,
               doctors[i].name,
               doctors[i].specialization,
               doctors[i].phone,
               doctors[i].consultation_fee,
               doctors[i].available ? "Available" : "On Leave");
    }
    print_line('=', 82);
}

void search_doctor_by_spec(void) {
    char query[MAX_TEXT];
    read_string("\nEnter specialization keyword (e.g., Cardio): ", query, sizeof(query));
    int found = 0;
    printf("\n");
    for (int i = 0; i < doctor_count; i++) {
        if (contains_case_insensitive(doctors[i].specialization, query)) {
            printf("  ID %d | %s | %s | Fee: Rs. %.2f | %s\n",
                   doctors[i].id, doctors[i].name, doctors[i].specialization,
                   doctors[i].consultation_fee,
                   doctors[i].available ? "Available" : "On Leave");
            found++;
        }
    }
    if (found == 0) printf("  [i] No doctors found for '%s'.\n", query);
}


void book_appointment(void) {
    if (appt_count >= MAX_APPTS) {
        printf("\n  [!] Appointment log is full.\n");
        return;
    }
    if (patient_count == 0 || doctor_count == 0) {
        printf("\n  [!] Ensure at least one patient and one doctor exist first.\n");
        return;
    }

    printf("\n--- Schedule Appointment ---\n");
    int pid = read_int("Enter Patient ID: ");
    int p_idx = find_patient_index(pid);
    if (p_idx == -1) {
        printf("  [!] Patient ID %d not found.\n", pid);
        return;
    }

    list_doctors();
    int did = read_int("Enter Doctor ID: ");
    int d_idx = find_doctor_index(did);
    if (d_idx == -1) {
        printf("  [!] Doctor ID %d not found.\n", did);
        return;
    }
    if (!doctors[d_idx].available) {
        printf("  [!] %s is currently on leave.\n", doctors[d_idx].name);
        return;
    }

    Appointment a;
    a.id = next_appt_id++;
    a.patient_id = pid;
    a.doctor_id = did;
    read_string("Date (DD/MM/YYYY): ", a.date, sizeof(a.date));
    read_string("Time Slot (e.g., 10:30 AM): ", a.time_slot, sizeof(a.time_slot));
    strcpy(a.status, "Scheduled");

    appts[appt_count++] = a;
    save_appts();
    printf("\n  [OK] Appointment #%d booked for %s with %s.\n",
           a.id, patients[p_idx].name, doctors[d_idx].name);
}

void list_appointments(void) {
    if (appt_count == 0) {
        printf("\n  [i] No appointments scheduled.\n");
        return;
    }

    printf("\n");
    print_line('=', 88);
    printf("%-6s %-20s %-20s %-12s %-12s %s\n",
           "Appt#", "Patient", "Doctor", "Date", "Time", "Status");
    print_line('-', 88);

    for (int i = 0; i < appt_count; i++) {
        int p_idx = find_patient_index(appts[i].patient_id);
        int d_idx = find_doctor_index(appts[i].doctor_id);
        const char *p_name = (p_idx != -1) ? patients[p_idx].name : "Unknown";
        const char *d_name = (d_idx != -1) ? doctors[d_idx].name : "Unknown";

        printf("%-6d %-20s %-20s %-12s %-12s %s\n",
               appts[i].id, p_name, d_name,
               appts[i].date, appts[i].time_slot, appts[i].status);
    }
    print_line('=', 88);
}

void cancel_appointment(void) {
    int id = read_int("\nEnter Appointment ID to cancel: ");
    int idx = find_appt_index(id);
    if (idx == -1) {
        printf("  [!] Appointment ID %d not found.\n", id);
        return;
    }
    strcpy(appts[idx].status, "Cancelled");
    save_appts();
    printf("  [OK] Appointment #%d marked as Cancelled.\n", id);
}


void generate_bill(void) {
    int pid = read_int("\nEnter Patient ID for billing: ");
    int p_idx = find_patient_index(pid);
    if (p_idx == -1) {
        printf("  [!] Patient ID %d not found.\n", pid);
        return;
    }

    Patient *p = &patients[p_idx];
    float room_rate = 0.0f;
    if (p->room_number > 0) {
        room_rate = read_float("Room charge per day (Rs.): ");
    }
    float consult_fee = read_float("Doctor consultation fee (Rs.): ");
    float medicine_fee = read_float("Medicines & lab tests total (Rs.): ");

    float room_total = room_rate * (float)p->admitted_days;
    float subtotal = room_total + consult_fee + medicine_fee;
    float gst = subtotal * 0.05f;   
    float grand_total = subtotal + gst;

    p->bill_amount = grand_total;
    save_patients();

    printf("\n");
    print_line('*', 50);
    printf("              HOSPITAL BILL RECEIPT\n");
    print_line('*', 50);
    printf("Patient ID      : %d\n", p->id);
    printf("Patient Name    : %s\n", p->name);
    printf("Diagnosis       : %s\n", p->diagnosis);
    print_line('-', 50);
    printf("Room Charges    : Rs. %10.2f (%d days)\n", room_total, p->admitted_days);
    printf("Consultation    : Rs. %10.2f\n", consult_fee);
    printf("Medicines/Labs  : Rs. %10.2f\n", medicine_fee);
    print_line('-', 50);
    printf("Subtotal        : Rs. %10.2f\n", subtotal);
    printf("GST (5%%)        : Rs. %10.2f\n", gst);
    print_line('-', 50);
    printf("TOTAL PAYABLE   : Rs. %10.2f\n", grand_total);
    print_line('*', 50);
}

void show_statistics(void) {
    int active = 0, discharged = 0;
    float total_revenue = 0.0f;
    for (int i = 0; i < patient_count; i++) {
        if (patients[i].is_discharged) discharged++;
        else active++;
        total_revenue += patients[i].bill_amount;
    }

    int scheduled = 0;
    for (int i = 0; i < appt_count; i++) {
        if (strcmp(appts[i].status, "Scheduled") == 0) scheduled++;
    }

    printf("\n--- Hospital Dashboard Summary ---\n");
    printf("Total Patients       : %d (Active: %d, Discharged: %d)\n",
           patient_count, active, discharged);
    printf("Total Doctors        : %d\n", doctor_count);
    printf("Upcoming Appointments: %d (Total logged: %d)\n",
           scheduled, appt_count);
    printf("Total Billed Amount  : Rs. %.2f\n", total_revenue);
}

void show_menu(void) {
    printf("\n");
    print_line('=', 42);
    printf("       HOSPITAL MANAGEMENT SYSTEM\n");
    print_line('=', 42);
    printf("  1. Register New Patient\n");
    printf("  2. List All Patients\n");
    printf("  3. Search Patient (ID / Name)\n");
    printf("  4. Update Patient Record\n");
    printf("  5. Discharge Patient\n");
    printf("  6. Add Doctor\n");
    printf("  7. List All Doctors\n");
    printf("  8. Search Doctor by Specialization\n");
    printf("  9. Book Appointment\n");
    printf(" 10. List All Appointments\n");
    printf(" 11. Cancel Appointment\n");
    printf(" 12. Generate Patient Bill\n");
    printf(" 13. View Hospital Summary\n");
    printf(" 14. Exit & Save\n");
    print_line('=', 42);
}

int main(void) {
    load_all_data();
    int choice;

    while (1) {
        show_menu();
        choice = read_int("Select an option (1-14): ");

        switch (choice) {
            case 1:  add_patient(); break;
            case 2:  list_patients(); break;
            case 3:  search_patient(); break;
            case 4:  update_patient(); break;
            case 5:  discharge_patient(); break;
            case 6:  add_doctor(); break;
            case 7:  list_doctors(); break;
            case 8:  search_doctor_by_spec(); break;
            case 9:  book_appointment(); break;
            case 10: list_appointments(); break;
            case 11: cancel_appointment(); break;
            case 12: generate_bill(); break;
            case 13: show_statistics(); break;
            case 14:
                save_all_data();
                printf("\nAll records saved. Exiting Hospital Management System.\n");
                return 0;
            default:
                printf("\n  [!] Invalid choice. Please enter 1 to 14.\n");
        }
    }
}
