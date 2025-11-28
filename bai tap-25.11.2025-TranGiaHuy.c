#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    char matId[20];
    char name[50];
    int qty;
    char unit[20];
    int status;
} Material;

Material materials[MAX];
int materialCount = 0;

int findMaterialIndex(char matId[]) {
	int i;
    for ( i = 0; i < materialCount; i++) {
        if (strcmp(materials[i].matId, matId) == 0) return i;
    }
    return -1;
}

void inputString(char *prompt, char *dest, int size) {
    while (1) {
        printf("%s", prompt);
        fgets(dest, size, stdin);
        dest[strcspn(dest, "\n")] = 0;
        int onlySpace = 1;
        int i;
        for ( i = 0; dest[i] != '\0'; i++) {
            if (dest[i] != ' ') {
                onlySpace = 0;
                break;
            }
        }
        if (strlen(dest) == 0 || onlySpace) {
            printf("Du lieu khong duoc de trong. Hay nhap lai.\n");
            continue;
        }
        break;
    }
}

void createMaterial() {
    if (materialCount >= MAX) {
        printf("Danh sach vat tu da day!\n");
        return;
    }

    Material m;
    inputString("Nhap ma vat tu: ", m.matId, sizeof(m.matId));
    if (findMaterialIndex(m.matId) != -1) {
        printf("Ma vat tu da ton tai.\n");
        return;
    }

    inputString("Nhap ten vat tu: ", m.name, sizeof(m.name));
    inputString("Nhap don vi tinh: ", m.unit, sizeof(m.unit));

    while (1) {
        printf("Nhap so luong ton kho: ");
        if (scanf("%d", &m.qty) != 1) {
            printf("So luong khong hop le. Hay nhap lai.\n");
            while (getchar() != '\n');
            continue;
        }
        if (m.qty < 0) {
            printf("So luong phai >= 0.\n");
            continue;
        }
        while (getchar() != '\n');
        break;
    }

    m.status = 1;
    materials[materialCount++] = m;
    printf("Them moi vat tu thanh cong\n");
}

void updateMaterial() {
    char matId[20];
    inputString("Nhap ma vat tu can cap nhat: ", matId, sizeof(matId));
    int index = findMaterialIndex(matId);

    if (index == -1) {
        printf("Vat tu khong ton tai.\n");
        return;
    }

    char name[50], unit[20];
    int qty;

    inputString("Nhap ten vat tu moi: ", name, sizeof(name));
    inputString("Nhap don vi moi: ", unit, sizeof(unit));

    while (1) {
        printf("Nhap so luong ton kho moi: ");
        if (scanf("%d", &qty) != 1) {
            printf("So luong khong hop le. Hay nhap lai.\n");
            while (getchar() != '\n');
            continue;
        }
        if (qty < 0) {
            printf("So luong phai >= 0.\n");
            continue;
        }
        while (getchar() != '\n');
        break;
    }

    strcpy(materials[index].name, name);
    strcpy(materials[index].unit, unit);
    materials[index].qty = qty;

    printf("Cap nhat vat tu thanh cong\n");
}

void manageStatus() {
    char matId[20];
    inputString("Nhap ma vat tu de thay doi trang thai: ", matId, sizeof(matId));
    int index = findMaterialIndex(matId);
    if (index == -1) {
        printf("Vat tu khong ton tai.\n");
        return;
    }

    printf("Trang thai hien tai: %s\n", materials[index].status ? "Active" : "Inactive");
    printf("Chon trang thai moi (1=Active, 0=Inactive): ");
    int newStatus;
    while (scanf("%d", &newStatus) != 1 || (newStatus != 0 && newStatus != 1)) {
        printf("Lua chon khong hop le. Nhap lai (1=Active, 0=Inactive): ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');
    materials[index].status = newStatus;
    printf("Cap nhat trang thai thanh cong\n");
}

void searchMaterial() {
    char keyword[50];
    inputString("Nhap ma hoac ten vat tu can tim: ", keyword, sizeof(keyword));
    int found = 0;
    int i;
    for ( i = 0; i < materialCount; i++) {
        if (strstr(materials[i].matId, keyword) || strstr(materials[i].name, keyword)) {
            printf("%s | %s | %d | %s | %s\n",
                   materials[i].matId,
                   materials[i].name,
                   materials[i].qty,
                   materials[i].unit,
                   materials[i].status ? "Active" : "Inactive");
            found = 1;
        }
    }
    if (!found) printf("Khong tim thay vat tu nao.\n");
}

void listMaterialsPaged() {
    if (materialCount == 0) {
        printf("Danh sach vat tu rong.\n");
        return;
    }

    int itemsPerPage = 10;
    int page = 1;
    int totalPages = (materialCount + itemsPerPage - 1) / itemsPerPage;

    while (1) {
        printf("\n--- Trang %d/%d ---\n", page, totalPages);

        int start = (page - 1) * itemsPerPage;
        int end = start + itemsPerPage;
        if (end > materialCount) end = materialCount;

        int i;
		for ( i = start; i < end; i++) {
            printf("%s | %s | %d | %s | %s\n",
                materials[i].matId,
                materials[i].name,
                materials[i].qty,
                materials[i].unit,
                materials[i].status ? "Active" : "Inactive");
        }

        printf("\nNhap page (0 de thoat): ");
        int newPage;
        if (scanf("%d", &newPage) != 1) {
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        if (newPage == 0) break;
        if (newPage >= 1 && newPage <= totalPages) page = newPage;
        else printf("Page khong hop le!\n");
    }
}

void sortMaterials() {
    if (materialCount == 0) {
        printf("Danh sach vat tu rong.\n");
        return;
    }

    int choice;
    printf("Chon kieu sap xep:\n1. Theo ten\n2. Theo so luong\nNhap lua chon: ");

    while (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Lua chon khong hop le. Nhap lai: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    int i,j;
	for ( i = 0; i < materialCount - 1; i++) {
		
        for ( j = i + 1; j < materialCount; j++) {
            int cmp = 0;

            if (choice == 1) cmp = strcmp(materials[i].name, materials[j].name) > 0;
            else cmp = materials[i].qty > materials[j].qty;

            if (cmp) {
                Material tmp = materials[i];
                materials[i] = materials[j];
                materials[j] = tmp;
            }
        }
    }

    printf("Sap xep thanh cong. Danh sach sau khi sap xep:\n");
    
	for ( i = 0; i < materialCount; i++) {
        printf("%s | %s | %d | %s | %s\n",
            materials[i].matId,
            materials[i].name,
            materials[i].qty,
            materials[i].unit,
            materials[i].status ? "Active" : "Inactive");
    }
}

void sampleData(){
	int i;
	Material m[10]={
	 {"01", "dep to ong", 1, "doi", 1},
        {"02", "ao ba lo", 10, "cai", 0},
        {"03", "ti vi", 90, "cai", 0},
        {"04", "tu lanh", 60, "cai", 1},
        {"05", "dieu hoa", 80, "cai", 1},
        {"06", "sofa", 56, "cai", 1},
        {"07", "ban hoc", 11, "cai", 0},
        {"08", "ghe ngoi", 12, "cai", 0},
        {"09", "laptop", 40, "cai", 0}
	};
	for ( i=0; i<9; i++) {
		materials[materialCount++] = m[i];

	}
}

void showMenu() {
    printf("=============================\n");
    printf("||          MENU           ||\n");
    printf("||1. Them vat tu moi       ||\n");
    printf("||2. Cap nhat vat tu       ||\n");
    printf("||3. Quan ly trang thai    ||\n");
    printf("||4. Tim kiem vat tu       ||\n");
    printf("||5. Danh sach vat tu      ||\n");
    printf("||6. Sap xep danh sach     ||\n");
    printf("||0. Thoat chuong trinh    ||\n");
    printf("||Nhap lua chon cua ban    ||\n");
    printf("=============================\n");
}

int main() {
    int choice;
    sampleData();
    do {
        showMenu();
        scanf("%d", &choice);
        while (getchar() != '\n');

        switch (choice) {
            case 1: createMaterial(); 
			break;
            case 2: updateMaterial(); 
			break;
            case 3: manageStatus(); 
			break;
            case 4: searchMaterial(); 
			break;
            case 5: listMaterialsPaged(); 
			break;
            case 6: sortMaterials(); 
			break;
            case 0: printf("Da thoat chuong trinh!\n"); 
			break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while (choice != 0);

    return 0;
}

