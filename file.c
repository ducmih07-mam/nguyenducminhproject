#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Employee {
    char empId[20];
    char name[100];
    char position[100];
    double baseSalary;
    int workDays;
};

struct TimeSheet {
    char longId[20];
    char empId[20];
    char date[20];
    char status[10];
};


void inputString(char *str, int maxLen, char *message) {
    while (1) {
        printf("%s", message);
        fgets(str, maxLen, stdin);
        str[strcspn(str, "\n")] = '\0';
        str[strcspn(str," ")] = '\0';

        if (strlen(str) == 0) {
            printf("Khong duoc de trong! Hay nhap lai!\n");
            continue;
        }
        return;
    }
}


double inputSalary() {
    char temp[100];
    double salary;
    char *endptr;

    while (1) {
        printf("Nhap luong co ban: ");
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';


        salary = strtod(temp, &endptr);

        if (endptr == temp || *endptr != '\0') {
            printf("Luong phai la so! Hay nhap lai!\n");
            continue;
        }
        if (salary <=0) {
            printf("Luong toi thieu lon hon 0! Hay nhap lai!\n");
            continue;
        }

        return salary;
    }
}


void addEmployee(struct Employee list[], int *empCount) {
    struct Employee e;


    while (1) {
        inputString(e.empId, sizeof(e.empId), "Nhap ID: ");

        int duplicate = 0;
        for (int i = 0; i < *empCount; i++) {
            if (strcmp(list[i].empId, e.empId) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate) {
            printf("ID da ton tai! Hay nhap ID khac!\n");
            continue;
        }
        break;
    }

    inputString(e.name, sizeof(e.name), "Nhap ten: ");
    inputString(e.position, sizeof(e.position), "Nhap chuc vu: ");
    e.baseSalary = inputSalary();
    e.workDays = 0;

    list[*empCount] = e;
    (*empCount)++;

    printf("Da them nhan vien thanh cong!\n");
}


void updateEmployee(struct Employee list[], int empCount) {
    char id[50];
    inputString(id, sizeof(id), "Nhap ID ban muon cap nhat: ");

    int pos = -1;
    for (int i = 0; i < empCount; i++) {
        if (strcmp(list[i].empId, id) == 0) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("Khong tim thay nhan vien!\n");
        return;
    }

    inputString(list[pos].position, sizeof(list[pos].position), "Nhap chuc vu moi: ");
    list[pos].baseSalary = inputSalary();

    printf("Cap nhat thanh cong!\n");
}


void deleteEmployee(struct Employee list[], int *empCount) {
    char id[50];

    while (1) {
        inputString(id, sizeof(id), "Nhap ID muon xoa: ");

        int pos = -1;
        for (int i = 0; i < *empCount; i++) {
            if (strcmp(list[i].empId, id) == 0) {
                pos = i;
                break;
            }
        }

        if (pos == -1) {
            printf("Khong tim thay nhan vien! Hay nhap lai!\n");
            continue; 
        }


        for (int i = pos; i < *empCount - 1; i++) {
            list[i] = list[i + 1];
        }
        (*empCount)--;

        printf("Da xoa thanh cong!\n");
        return;
    }
}

//case 4 phan trang
void displayEmployee(struct Employee list[], int empCount) {
    if (empCount == 0) {
        printf("Khong co nhan vien nao!\n");
        return;
    }

    int pageSize = 5;
    int totalPage = (empCount + pageSize - 1) / pageSize;
    int page = 1;

    while (1) {
        system("cls");
        printf("===== DANH SACH NHAN VIEN (Trang %d/%d) =====\n", page, totalPage);

        int start = (page - 1) * pageSize;
        int end = start + pageSize;
        if (end > empCount) end = empCount;

        for (int i = start; i < end; i++) {
            printf("\n-------------------------------------------------------------------\n");
            printf("%d. empId: %s | Ten: %s | Chuc vu: %s | Luong: %.2lf | WorkDay: %d\n",
                   i + 1, list[i].empId, list[i].name, list[i].position,
                   list[i].baseSalary, list[i].workDays);
        }

        printf("\n=== Dieu huong ===\n");
        printf("n - Trang tiep | a - Trang truoc | g - Nhay den trang | b - Thoat\n");
        printf("Nhap lua chon: ");

        char c;
        scanf(" %c", &c);

        if (c == 'n' || c == 'N') {
            if (page < totalPage) page++;
        }
        else if (c == 'a' || c == 'A') {
            if (page > 1) page--;
        }
        else if (c == 'g' || c == 'G') {
            int go;
            printf("Nhap trang muon xem (1-%d): ", totalPage);
            scanf("%d", &go);

            if (go >= 1 && go <= totalPage)
                page = go;
            else
                printf("Trang khong hop le!\n");
        }
        else if (c == 'b' || c == 'B') {
            break;
        }
    }
}


void searchEmployee(struct Employee list[], int empCount) {
    char searchName[100];
    inputString(searchName, sizeof(searchName), "Nhap ten can tim: ");

    int found = 0;

    for (int i = 0; i < empCount; i++) {
        if (strcmp(list[i].name, searchName) == 0) {
            printf("\nTim thay!\n");
            printf("ID: %s | Ten: %s | Chuc vu: %s | Luong: %.2lf | WorkDay: %d\n",
                   list[i].empId, list[i].name, list[i].position,
                   list[i].baseSalary, list[i].workDays);
            found = 1;
        }
    }

    if (!found) printf("Khong tim thay nhan vien!\n");
}


void arrangeEmployee(struct Employee list[], int empCount) {
    if (empCount < 2) {
        printf("Khong du nhan vien de sap xep!\n");
        return;
    }

    int choice;
    printf("1. Tang dan (Luong)\n2. Giam dan (Luong)\nChon: ");
    scanf("%d", &choice);
    getchar();

    if (choice != 1 && choice != 2) {
        printf("Lua chon khong hop le!\n");
        return;
    }

    for (int i = 0; i < empCount - 1; i++) {
        for (int j = i + 1; j < empCount; j++) {

            int condition = 0;

            if (choice == 1 && list[i].baseSalary > list[j].baseSalary)
                condition = 1;
            if (choice == 2 && list[i].baseSalary < list[j].baseSalary)
                condition = 1;

            if (condition) {
                struct Employee temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }

    printf("Da sap xep thanh cong!\n");
}

// =================== CASE 7: NHÂN VIÊN CHẤM CÔNG ===================
void timekeepingEmployee(struct Employee list[], struct TimeSheet tsh[], int empCount, int *tsCount) {
    char id[100];
    char date[100];
        inputString(id, sizeof(id), "Nhap ma nhan vien can cham cong: ");


    int pos = -1;
    for (int i = 0; i < empCount; i++) {
        if (strcmp(list[i].empId, id) == 0) {
            pos = i; 
            break; 
        }
    }
        if (pos == -1) {
        printf("Khong tim thay nhan vien can cham cong!!\n");
        return; 
    }


    inputString(date, sizeof(date), "Nhap ngay muon cham cong (Ngay/Thang/Nam): ");


    for (int i = 0; i < *tsCount; i++) {
        if (strcmp(tsh[i].empId, id) == 0 && strcmp(tsh[i].date, date) == 0) {
            printf("Ngay nay nhan vien da cham cong roi!!\n");
            return;
        }
    }

    // Tăng số ngày công của nhân viên
    list[pos].workDays++;

    
    sprintf(tsh[*tsCount].longId, "%d", *tsCount + 1);  // Tạo ID tự động
    strcpy(tsh[*tsCount].empId, id);      // Sao chép mã NV
    strcpy(tsh[*tsCount].date, date);     // Sao chép ngày
    strcpy(tsh[*tsCount].status, "Di lam"); // Mặc định trạng thái "Đi làm"

    (*tsCount)++;  // Tăng số lượng bản ghi chấm công
    printf("Cham cong thanh cong!\nCam on ban da cong hien vi cong ty!\n");
}

// =================== CASE 8: CHECK BẢNG CHẤM CÔNG ===================
void checkTimeSheet(struct Employee list[], struct TimeSheet tsh[], int empCount, int tsCount) {
    char id[100];
    

    inputString(id, sizeof(id), "Nhap nhan vien muon xem bang cham cong: ");		
    

    int find = 0; 
    for (int i = 0; i < empCount; i++) {
        if (strcmp(list[i].empId, id) == 0) {
            find = 1;
            break; 
        }
    }
    
    if (!find) {
        printf("Khong tim thay nhan vien!!\nHay check lai xem nha\n");
        return; 
    }
    

    int found = 0; 
    printf("\n=== BANG CHAM CONG CUA NHAN VIEN %s ===\n", id);
    
    for (int i = 0; i < tsCount; i++) {
        if(strcmp(tsh[i].empId, id) == 0) {
            printf("Ma log: %s | Ngay: %s || Trang thai: %s\n", 
                   tsh[i].longId, tsh[i].date, tsh[i].status);
            found = 1;
        }
    }
    
    if (!found) {
        printf("Khong co nhan vien nao cham cong ngay nao!!\n");
    }
}

int main() {
    struct Employee list[100];
    struct TimeSheet tsh[100];
    int tsCount = 0;
    int choice;
    int empCount = 0;

    do {
        printf("\n||-------------------MENU------------------||\n"); 
		printf("||     1.them nhan vien moi                \n");
		printf("||     2.cap nhat ho so                    \n");
		printf("||     3.sa thai nhan vien                 \n");
		printf("||     4.hien thi danh sach nhan vien      \n");
		printf("||     5.tra cuu nhan vien                 \n");
		printf("||     6.sap xep danh sach                 \n");
		printf("||     7.nhan vien cham cong               \n");
		printf("||     8.check bang cham cong              \n");
		printf("||     9.thoat!                            \n");
		printf("||-----------------------------------------\n");
		printf("nhap lua chon cua ban: ");

        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: 
			addEmployee(list, &empCount); 
			break;
            case 2: 
			updateEmployee(list, empCount); 
			break;
            case 3: 
			deleteEmployee(list, &empCount); 
			break;
            case 4: 
			displayEmployee(list, empCount); 
			break;
            case 5: 
			searchEmployee(list, empCount); 
			break;
            case 6: 
			arrangeEmployee(list, empCount); 
			break;
			case 7:
			timekeepingEmployee(list, tsh, empCount, &tsCount);
			break; 
			case 8:
			checkTimeSheet(list, tsh, empCount, tsCount);
			break;
            case 9: 
			printf("Thoat chuong trinh!\n"); 
			break; 
            default: printf("Lua chon khong hop le!\n");
        }

    } while (choice != 9);

    return 0;
}