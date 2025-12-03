#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>


struct Patient {
    char cardId[10];
    char name[50];
    char phone[15];
    double debt;
    int visitDays;
};

struct Record {
    char cardId[10];
    int day;
    int month;
    int year;
    int status; 
};

struct Record records[500];
int totalRecords = 0;

void flush_stdin() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

void enterstring(char *dest, int size) {
    while (1) {
        if (fgets(dest, size, stdin) == NULL) return;
        
        size_t len = strlen(dest);
        if (len > 0 && dest[len - 1] == '\n') {
            dest[len - 1] = '\0';
        } else {
            if (len == size - 1) flush_stdin();
        }

        if (strlen(dest) == 0) {
            continue; 
        }
        
        break; 
    }
}

void enteroptionalstring(char *dest, int size) {
    if (fgets(dest, size, stdin) == NULL) {
        dest[0] = '\0'; 
        return;
    }
    
    size_t len = strlen(dest);
    if (len > 0 && dest[len - 1] == '\n') {
        dest[len - 1] = '\0';
    } else {
        if (len == size - 1) flush_stdin(); 
    }
}

int isValidName(const char *name) {
    int hasValidChar = 0;
    
    for (int i = 0; name[i] != '\0'; i++) {
        unsigned char c = (unsigned char)name[i];

        if (isdigit(c)) {
            return 0; 
        }

        if (!isspace(c)) {
            hasValidChar = 1;
        }
    }
    
    return hasValidChar; 
}

int isValidCardId(const char *cardId) {
    int len = strlen(cardId);
    if (len == 0 || len >= 10) return 0; 
    for (int i = 0; i < len; i++) {
        if (!isdigit((unsigned char)cardId[i])) return 0;
    }
    return 1;
}

int getValidInt(int min, int max) {
    int value;
    char buffer[100];
    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len - 1] == '\n') {
                buffer[len - 1] = '\0';
            }
            if (strlen(buffer) == 0) continue;

            char *endptr;
            value = strtol(buffer, &endptr, 10);

            if (endptr != buffer && *endptr == '\0') {
                if (value >= min && value <= max) {
                    return value;
                } else {
                    printf("Vui long nhap so tu %d den %d: ", min, max);
                }
            } else {
                printf("Nhap sai dinh dang! Vui long nhap so: ");
            }
        }
    }
}

int checkExistingRecord(const char *cardId, int day, int month, int year) {
    for (int i = 0; i < totalRecords; i++) {
        if (strcmp(records[i].cardId, cardId) == 0 &&
            records[i].day == day &&
            records[i].month == month &&
            records[i].year == year) {
            return 1;
        }
    }
    return 0;
}

void getValidDate(int *day, int *month, int *year) {
    printf("Nhap Nam (VD: 2025): ");
    *year = getValidInt(2000, 2100); 
    printf("Nhap Thang (1-12): ");
    *month = getValidInt(1, 12);
    
    int maxDay;
    if (*month == 4 || *month == 6 || *month == 9 || *month == 11) {
        maxDay = 30;
    } else if (*month == 2) {
        int isLeap = (*year % 4 == 0 && *year % 100 != 0) || (*year % 400 == 0);
        maxDay = isLeap ? 29 : 28;
    } else {
        maxDay = 31;
    }
    
    printf("Nhap Ngay (1-%d): ", maxDay);
    *day = getValidInt(1, maxDay);
}


int menuAll() { 
    printf("||======QUAN LY PHONG KHAM=======||\n");
    printf("||      1. Quan ly Benh nhan     ||\n");
    printf("||      2. Quan ly Ho so kham    ||\n");
    printf("||      3. Thoat                 ||\n");
    printf("||===============================||\n");
    printf("Nhap lua chon: ");
    return getValidInt(1, 3);
}
int menuPatient() {
    printf("||==========QUAN LY BENH NHAN==========||\n");
    printf("||   1. Tiep nhan benh nhan            ||\n"); 
    printf("||   2. Cap nhat thong tin             ||\n"); 
    printf("||   3. Xuat vien                      ||\n"); 
    printf("||   4. Hien thi danh sach benh nhan   ||\n"); 
    printf("||   5. Tim kiem benh nhan             ||\n"); 
    printf("||   6. Sap xep benh nhan              ||\n"); 
    printf("||   7. Quay lai menu chinh            ||\n");
    printf("||=====================================||\n");
    printf("Nhap lua chon: ");
    return getValidInt(1, 7);
}

int menuRecord() {
    printf("\n||======QUAN LY HO SO KHAM=======||\n");
    printf("||      1. Ghi nhan kham benh    ||\n"); 
    printf("||      2. Xem lich su kham      ||\n");
    printf("||      3. Quay lai menu chinh   ||\n");
    printf("||===============================||\n");
    printf("Nhap lua chon: ");
    return getValidInt(1, 3);
}

int isValidPhone(const char *phone) {
    int len = strlen(phone);
    if (len < 9 || len > 11) return 0;
    for (int i = 0; i < len; i++) {
        if (!isdigit((unsigned char)phone[i])) return 0;
    }
    return 1;
}

int findPatientIndexByCardId(struct Patient patients[], int total, const char *cardId) {
    for (int i = 0; i < total; i++) {
        if (strcmp(patients[i].cardId, cardId) == 0) return i;
    }
    return -1;
}

int phoneExists(struct Patient patients[], int total, const char *phone, int ignoreIndex) {
    for (int i = 0; i < total; i++) {
        if (i == ignoreIndex) continue;
        if (strcmp(patients[i].phone, phone) == 0) return 1;
    }
    return 0;
}

int getNumber(char suggest[], int min, int max) {
    int number;
    printf("%s: ", suggest);
    number = getValidInt(min, max);
    return number;
}

void addPatient(struct Patient patients[], int *total) {
    int maxPatients = 100;
    int n, i, j;

    if (*total >= maxPatients) {
        printf("Danh sach benh nhan da day! Khong the them.\n");
        return;
    }

    printf("Nhap so luong benh nhan muon them (toi da %d): ", maxPatients - *total);
    n = getValidInt(1, maxPatients - *total);

    for (i = 0; i < n; i++) {
        int index = *total;
        int duplicate;

        printf("\n--- Nhap thong tin benh nhan thu %d ---\n", index + 1);

        do {
            duplicate = 0;
            printf("Nhap Ma ho so (cardId): ");
            enterstring(patients[index].cardId, sizeof(patients[index].cardId));

            if (!isValidCardId(patients[index].cardId)) {
                printf("Ma ho so chi duoc chua so va phai co do dai hop le!\n");
                duplicate = 1;
                continue;
            }

            for (j = 0; j < *total; j++) {
                if (strcmp(patients[j].cardId, patients[index].cardId) == 0) {
                    printf("Ma ho so da ton tai!\n");
                    duplicate = 1;
                    break;
                }
            }
        } while (duplicate);

        do {
            printf("Nhap Ten benh nhan: ");
            enterstring(patients[index].name, sizeof(patients[index].name));

            if (!isValidName(patients[index].name)) {
                printf("Ten khong hop le (khong duoc rong, chi chua khoang trang, hoac chua so).\n");
                continue;
            }
            break; 
        } while (1); 

        do {
            printf("Nhap So dien thoai: ");
            enterstring(patients[index].phone, sizeof(patients[index].phone));

            if (!isValidPhone(patients[index].phone)) {
                printf("SDT khong hop le.\n");
                continue;
            }

            if (phoneExists(patients, *total, patients[index].phone, -1)) {
                printf("SDT da ton tai!\n");
                continue;
            }

            break;
        } while (1);

        do {
            char debtInput[50];
            printf("Nhap Cong no hien tai: ");
            enterstring(debtInput, sizeof(debtInput));

            char *endptr;
            patients[index].debt = strtod(debtInput, &endptr);

            if (endptr == debtInput || *endptr != '\0' || patients[index].debt < 0) {
                printf("Cong no phai la so >= 0\n");
                patients[index].debt = -1;
            }
        } while (patients[index].debt < 0);

        patients[index].visitDays = 0;
        (*total)++;
    }
    printf("Them thanh cong %d benh nhan!\n", n);
}

void addRecord(struct Patient patients[], int totalPatients) {
    if (totalPatients == 0) {
        printf("Danh sach benh nhan trong! Khong the ghi nhan.\n");
        return;
    }

    char cardId[10];
    int idx = -1;
    do {
        printf("\nNhap Ma ho so benh nhan (cardId) de ghi nhan (Nhap 0 de huy): ");
        enterstring(cardId, sizeof(cardId));

        if (strcmp(cardId, "0") == 0) {
            printf("Da huy thao tac ghi nhan.\n");
            return;
        }

        if (!isValidCardId(cardId)) {
            printf("Ma ho so khong hop le.\n");
            continue;
        }

        idx = findPatientIndexByCardId(patients, totalPatients, cardId);
        if (idx == -1) {
            printf("Khong tim thay benh nhan voi Ma ho so %s! Vui long nhap lai.\n", cardId);
        }
    } while (idx == -1);

    int day, month, year;
    int isDuplicate;
    do {
        printf("\n--- Nhap ngay kham cho benh nhan %s (%s) ---\n", patients[idx].cardId, patients[idx].name);
        getValidDate(&day, &month, &year);

        isDuplicate = checkExistingRecord(cardId, day, month, year);

        if (isDuplicate) {
            printf("Loi: Benh nhan da co lich kham vao ngay %d/%d/%d. Vui long nhap ngay khac!\n", 
                   day, month, year);
        }
    } while (isDuplicate);

    if (totalRecords < 500) { 
        strcpy(records[totalRecords].cardId, cardId);
        records[totalRecords].day = day;
        records[totalRecords].month = month;
        records[totalRecords].year = year;
        records[totalRecords].status = 1;
        totalRecords++;
    } else {
        printf("Canh bao: Danh sach Records da day! Khong the them record moi.\n");
        return;
    }
     
    patients[idx].visitDays++;
    
    printf("\n--- GHI NHAN KHAM BENH THÀNH CÔNG ---\n");
    printf("Benh nhan: %s\n", patients[idx].name);
    printf("Ngay kham: %d/%d/%d\n", day, month, year);
    printf("So ngay kham moi: %d\n", patients[idx].visitDays);
}


void viewRecords(struct Patient patients[], int totalPatients) {
    if (totalRecords == 0) {
        printf("Hien chua co Record kham benh nao trong he thong.\n");
        return;
    }

    char cardId[10];
    int idx = -1;
    
    do {
        printf("\nNhap Ma ho so benh nhan (cardId) can xem lich su (Nhap 0 de huy): ");
        enterstring(cardId, sizeof(cardId));

        if (strcmp(cardId, "0") == 0) {
            printf("Da huy thao tac xem lich su.\n");
            return;
        }

        if (!isValidCardId(cardId)) {
            printf("Ma ho so khong hop le.\n");
            continue;
        }

        idx = findPatientIndexByCardId(patients, totalPatients, cardId);
        if (idx == -1) {
            printf("Khong tim thay benh nhan voi Ma ho so %s! Vui long nhap lai.\n", cardId);
        }
    } while (idx == -1);
    
    printf("\n--- Lich su kham benh nhan: %s ---\n", patients[idx].name);
    
    int foundCount = 0;
    printf("%-5s %-12s %-15s\n", "STT", "Ngay Kham", "Trang Thai");
    printf("-----------------------------------\n");

    for (int i = 0; i < totalRecords; i++) {
        if (strcmp(records[i].cardId, cardId) == 0) {
            foundCount++;
            char statusStr[15];
            if (records[i].status == 1) {
                strcpy(statusStr, "DA KHAM");
            } else {
                strcpy(statusStr, "KHAC"); 
            }
            
            printf("%-5d %02d/%02d/%d %-15s\n",
                foundCount,
                records[i].day,
                records[i].month,
                records[i].year,
                statusStr);
        }
    }

    if (foundCount == 0) {
        printf("Benh nhan nay chua co lich su kham benh nao duoc ghi nhan.\n");
    } else {
        printf("-----------------------------------\n");
        printf("Tong cong: %d lan kham.\n", foundCount);
    }
}


void showPatients(struct Patient patients[], int total) {
    if (total == 0) {
        printf("Danh sach benh nhan trong!\n");
        return;
    }

	int pageSize = 5 ; 
    int totalPage = (total + pageSize - 1) / pageSize;
    int currentPage = 1;

    while (1) {
        printf("\n--- DANH SACH BENH NHAN (Trang %d/%d) ---\n", currentPage, totalPage);
        printf("\n%-10s %-25s %-15s %-10s %-10s\n", "Ma HS", "Ho Ten", "SDT", "Cong No", "Ngay Kham");
        printf("--------------------------------------------------------------------------\n");

        int start = (currentPage - 1) * pageSize;
        int end = start + pageSize;
        if (end > total) end = total;

        for (int i = start; i < end; i++) {
            printf("%-10s %-25s %-15s %-10.2f %-10d\n",
                patients[i].cardId,
                patients[i].name,
                patients[i].phone,
                patients[i].debt,
                patients[i].visitDays);
        }

        printf("--------------------------------------------------------------------------\n");
        printf("Nhap so trang muon xem (1 den %d) hoac nhap 0 de quay lai: ", totalPage);
        
        int choice = getValidInt(0, totalPage); 

        if (choice == 0) {
            printf("Quay lai menu quan ly benh nhan...\n");
            break; 
        } else {
            currentPage = choice; 
        }
    }
}

void updatePatient(struct Patient patients[], int total) {
    if (total == 0) {
        printf("Danh sach trong!\n");
        return;
    }

    char cardId[10];
    int idx = -1;
    
    do {
        printf("Nhap Ma ho so can cap nhat : ");
        enteroptionalstring(cardId, sizeof(cardId)); 

        if (strlen(cardId) == 0) {
            printf("Da huy thao tac cap nhat.\n");
            return; 
        }

        if (!isValidCardId(cardId)) {
            printf("Ma ho so khong hop le!\n");
            continue;
        }

        idx = findPatientIndexByCardId(patients, total, cardId);
        if (idx == -1) {
            printf("Khong tim thay benh nhan voi Ma ho so %s! Vui long nhap lai.\n", cardId);
            continue; 
        }

        break; 
    } while (1);

    printf("\n--- Cap nhat thong tin cho benh nhan %s ---\n", patients[idx].cardId);

    char newName[50];
    do {
        printf("Nhap ten moi (hien tai: %s : )", patients[idx].name);
        enteroptionalstring(newName, sizeof(newName));

        if (strlen(newName) == 0) break; 
        
        if (!isValidName(newName)) {
            printf("Ten khong hop le (khong duoc rong, chi chua khoang trang, hoac chua so).\n");
            continue;
        }
        
        strncpy(patients[idx].name, newName, sizeof(patients[idx].name) - 1);
        patients[idx].name[sizeof(patients[idx].name) - 1] = '\0';
        break;

    } while (1);
	
    char newPhone[15];
    do {
        printf("Nhap SDT moi (hien tai: %s): ", patients[idx].phone);
        enteroptionalstring(newPhone, sizeof(newPhone));

        if (strlen(newPhone) == 0) break; 

        if (!isValidPhone(newPhone)) {
            printf("SDT khong hop le.\n");
            continue;
        }

        if (phoneExists(patients, total, newPhone, idx)) {
            printf("SDT da ton tai!\n");
            continue;
        }

        strncpy(patients[idx].phone, newPhone, sizeof(patients[idx].phone) - 1);
        patients[idx].phone[sizeof(patients[idx].phone) - 1] = '\0';
        break;
    } while (1);

    char debtInput[50];
    double newDebt;
    do {
        printf("Nhap cong no moi (hien tai: %.2f): ", patients[idx].debt);
        enteroptionalstring(debtInput, sizeof(debtInput));

        if (strlen(debtInput) == 0) {
            break; 
        }

        char *endptr;
        newDebt = strtod(debtInput, &endptr);

        if (endptr == debtInput || *endptr != '\0' || newDebt < 0) {
            printf("Cong no phai la so >= 0 va dung dinh dang!\n");
        } else {
            patients[idx].debt = newDebt;
            break; 
        }
    } while (1); 

    printf("Cap nhat thanh cong!\n");
}

void dischargePatient(struct Patient patients[], int *total) {
    if (*total == 0) {
        printf("Danh sach trong!\n");
        return;
    }

    char cardId[10];
    printf("Nhap Ma ho so muon xuat vien: ");
    enterstring(cardId, sizeof(cardId));

    if (!isValidCardId(cardId)) {
        printf("Ma ho so khong hop le!\n");
        return;
    }

    int idx = findPatientIndexByCardId(patients, *total, cardId);
    if (idx == -1) {
        printf("Khong tim thay benh nhan!\n");
        return;
    }

    if (patients[idx].debt > 0) {
        printf("Khong the xuat vien, con no %.2f!\n", patients[idx].debt);
        return;
    }

    printf("Xac nhan xuat vien? (y/n): ");
    char c[10];
    enterstring(c, sizeof(c));

    if (c[0] == 'y' || c[0] == 'Y') {
        for (int i = idx; i < *total - 1; i++) {
            patients[i] = patients[i + 1];
        }
        (*total)--;
        printf("Xuat vien thanh cong!\n");
    } else {
        printf("Da huy thao tac.\n");
    }
}

void searchPatient(struct Patient patients[],int total){
	if(total == 0){
		printf("Danh sach trong!\n");
		return ;
	}
	char searchPatient[50]; 
	printf("nhap ten can tim kiem:");
	enterstring(searchPatient,sizeof(searchPatient));
	
	if(strlen(searchPatient) == 0){
		printf("Chuoi tim kiem khong duoc rong\n");
		return ;
	}
	char lowersearchPatient[50];
	strcpy(lowersearchPatient,searchPatient); 
	for (int i = 0; lowersearchPatient[i]; i++) {
        lowersearchPatient[i] = tolower((unsigned char)lowersearchPatient[i]);
    }
      int foundCount = 0;
      printf("\n%-10s %-25s %-15s %-10s %-10s\n", "Ma HS", "Ho Ten", "SDT", "Cong No", "Ngay Kham");
      printf("--------------------------------------------------------------------------\n");
	 for (int i = 0; i < total; i++) {
        char lowerPatient[50];
        strcpy(lowerPatient, patients[i].name);
        
        for (int j = 0; lowerPatient[j]; j++) {
            lowerPatient[j] = tolower((unsigned char)lowerPatient[j]);
        }

        if (strstr(lowerPatient, lowersearchPatient) != NULL) {
            printf("%-10s %-25s %-15s %-10.2f %-10d\n",
                patients[i].cardId,
                patients[i].name,
                patients[i].phone,
                patients[i].debt,
                patients[i].visitDays);
            foundCount++;
        }
    }
    
    if (foundCount == 0) {
        printf("Khong tim thay benh nhan nao voi ten chua chuoi '%s'.\n", searchPatient);
    } else {
        printf("--------------------------------------------------------------------------\n");
        printf("Tim thay %d benh nhan.\n", foundCount);
    }
}

int sortOrder = 1; 

int comparePatientsByDebt(const void *a, const void *b) {
    struct Patient *p1 = (struct Patient *)a;
    struct Patient *p2 = (struct Patient *)b;
    
    if (p1->debt < p2->debt) {
        return -1 * sortOrder; 
    } else if (p1->debt > p2->debt) {
        return 1 * sortOrder;  
    } else {
        return 0; 
    }
}

void sortPatientsByDebt(struct Patient patients[], int total) {
    if (total == 0) {
        printf("Danh sach benh nhan hien dang trung.\n");
        return;
    }

    printf("\n--- Sap xep benh nhan theo cong no ---\n");
    printf("Nhap lua chon:\n");
    printf("1 – Tang dan \n");
    printf("2 – Giam dan \n");
    printf("Vui long chon 1 hoac 2 : ");
    
    int choice = getValidInt(1, 2);

    if (choice == 1) {
        sortOrder = 1;
        printf("Dang sap xep tang dan theo cong no\n");
    } else {
        sortOrder = -1; 
        printf("Dang sap xep giam dan theo cong no\n");
    }

    qsort(patients, total, sizeof(struct Patient), comparePatientsByDebt);

    printf("Danh sach benh nhan da duoc sap xep xong:\n");
    
    printf("\n%-10s %-25s %-15s %-10s %-10s\n", "Ma HS", "Ho Ten", "SDT", "Cong No", "Ngay Kham");
    printf("--------------------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-10s %-25s %-15s %-10.2f %-10d\n",
            patients[i].cardId,
            patients[i].name,
            patients[i].phone,
            patients[i].debt,
            patients[i].visitDays);
    }
    printf("--------------------------------------------------------------------------\n");
}

int main() {
    struct Patient patients[100];
    int totalPatients = 0;
    int choice;
    do {
        choice = menuAll();
        switch (choice) {
        case 1: { 
            int subChoice;
            do {
                subChoice = menuPatient();
                switch (subChoice) {
                case 1:
                    addPatient(patients, &totalPatients);break;
                case 2:
                    updatePatient(patients, totalPatients);break;
                case 3:
                    dischargePatient(patients, &totalPatients);break;
                case 4:
                    showPatients(patients, totalPatients);break;
                case 5:
                	searchPatient(patients, totalPatients);break;
                case 6: 
                    sortPatientsByDebt(patients, totalPatients);break;
                case 7:
                    printf("Quay lai menu chinh...\n");break;
                }
            } while (subChoice != 7); break;
        }
        case 2: { 
            int recordChoice;
            do {
                recordChoice = menuRecord();
                
                switch (recordChoice) {
                    case 1:
                        addRecord(patients, totalPatients);break;
                    case 2:
                        viewRecords(patients, totalPatients); break;
                    case 3:
                        printf("Quay lai menu chinh...\n");
                        break;
                }
            } while (recordChoice != 3);
            break;
        }
        case 3:
            printf("Bye bye!\n");break;
        }
    } while (choice != 3);

    return 0;
}
