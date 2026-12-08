#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define AVAILABLE 1
#define BOOKED 2
#define SOLD 3
#define ACTIVE 1
#define COMPLETED 2
#define CANCELLED 3
struct Car {
    int carID;
    int category;
    int model;
    char carName[100];
    char color[50];
    int purchaseCost;
    int sellingPrice;
    int status;
};
struct Expense {
    int expenseID;
    char category[50];
    char description[100];
    int amount;
    char date[20];
};
struct Booking {
    int bookingID;
    int carID;
    char carName[100];
    char color[50];
    char name[50];
    char phone[20];
    char cnic[20];
    char city[50];
    char address[100];
    char date[20];
    char time[20];
    int filer;
    int price;
    double taxAmount;
    double totalPrice;
    int installments;
    int months;
    double interestRate;
    double downPayment;
    double remaining;
    double totalAmount;
    double monthly;
    int status;
};
struct TestDrive {
    int driveID;
    char carName[100];
    char name[50];
    char phone[20];
    char city[50];
    char date[20];
    char time[20];
};
struct Service {
    int serviceID;
    char name[50];
    char phone[20];
    char carModel[100];
    char registration[30];
    char serviceName[50];
    int charge;
};
int readNumber() {
    int number, c;
    while (scanf("%d", &number) != 1) {
        if (feof(stdin))
            exit(0);
        printf("Invalid input, please enter a number: ");
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        if (c == EOF)
            exit(0);
    }
    while ((c = getchar()) != '\n' && c != EOF)
        ;
    return number;
}
struct CarData {
    int category;
    int model;
    char name[100];
    char menuName[120];
    int price;
    int initialStock;
    int colorCount;
    char colors[6][50];
    char specs[10][100];
    int seats;
    char features[22][100];
};
void trimText(char *text) {
    int length = strlen(text);
    while (length > 0 && (text[length - 1] == '\n' || text[length - 1] == '\r' || text[length - 1] == ' '))
        text[--length] = '\0';
    while (*text == ' ')
        memmove(text, text + 1, strlen(text));
}
int getCategoryNumber(char *name) {
    if (strcmp(name, "COMPACT SEDAN") == 0) return 1;
    if (strcmp(name, "SEDAN") == 0) return 2;
    if (strcmp(name, "SUV") == 0) return 3;
    if (strcmp(name, "GR (GAZOO RACING)") == 0) return 4;
    return 0;
}
int getPrice(char *value) {
    char digits[30];
    int i, j = 0;
    for (i = 0; value[i] != '\0'; i++)
        if (value[i] >= '0' && value[i] <= '9')
            digits[j++] = value[i];
    digits[j] = '\0';
    return atoi(digits);
}
int loadCarData(int category, int model, struct CarData *data) {
    FILE *fp = fopen("car_data.txt", "r");
    char line[5000], heading[100], value[500];
    char *marker, *colon;
    int currentCategory, currentModel, section = 0, specCount = 0, featureCount = 0;
    if (fp == NULL)
        return 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        marker = strstr(line, " | MODEL ");
        if (marker != NULL) {
            *marker = '\0';
            strcpy(heading, line);
            trimText(heading);
            currentCategory = getCategoryNumber(heading);
            currentModel = atoi(marker + 9);
            if (currentCategory == category && currentModel == model) {
                memset(data, 0, sizeof(*data));
                data->category = category;
                data->model = model;
                section = 0;
                specCount = 0;
                featureCount = 0;
                while (fgets(line, sizeof(line), fp) != NULL) {
                    if (strstr(line, " | MODEL ") != NULL)
                        break;
                    trimText(line);
                    if (strncmp(line, "Model name:", 11) == 0) {
                        strcpy(data->name, line + 11);
                        trimText(data->name);
                    } else if (strncmp(line, "Menu display name:", 18) == 0) {
                        strcpy(data->menuName, line + 18);
                        trimText(data->menuName);
                    } else if (strncmp(line, "Price:", 6) == 0) {
                        data->price = getPrice(line);
                    } else if (strncmp(line, "Initial stock:", 14) == 0) {
                        data->initialStock = atoi(line + 14);
                    } else if (strcmp(line, "AVAILABLE COLORS:") == 0) {
                        section = 1;
                    } else if (strcmp(line, "SPECIFICATIONS:") == 0) {
                        section = 2;
                    } else if (strcmp(line, "FEATURES:") == 0) {
                        section = 3;
                    } else if (line[0] != '\0' && line[0] != '-') {
                        colon = strchr(line, ':');
                        if (section == 1) {
                            marker = strchr(line, '.');
                            if (marker != NULL && data->colorCount < 6) {
                                strcpy(data->colors[data->colorCount], marker + 1);
                                trimText(data->colors[data->colorCount]);
                                data->colorCount++;
                            }
                        } else if (colon != NULL && section == 2 && specCount < 10) {
                            strcpy(value, colon + 1);
                            trimText(value);
                            if (specCount < 7)
                                strcpy(data->specs[specCount], value);
                            else if (specCount == 7)
                                data->seats = atoi(value);
                            else
                                strcpy(data->specs[specCount], value);
                            specCount++;
                        } else if (colon != NULL && section == 3 && featureCount < 22) {
                            strcpy(data->features[featureCount++], colon + 1);
                            trimText(data->features[featureCount - 1]);
                        }
                    }
                }
                fclose(fp);
                return data->name[0] != '\0' && data->menuName[0] != '\0';
            }
        }
    }
    fclose(fp);
    return 0;
}
void carcategory() {
    printf("\nCategory Of Cars:\n" "1.Compact Sedan\n" "2.Sedan\n" "3.SUV's\n" "4.GR(Gazoo Racing)\n");
}
void showModels(int category) {
    struct CarData data;
    int model;
    if (category == 1)
        printf("\n===COMPACT SEDAN===\n\n===TOYOTA YARIS===\n");
    else if (category == 2)
        printf("\n===SEDAN===\n\n===TOYOTA COROLLA===\n");
    else if (category == 3)
        printf("\n===SUV===\n\n===TOYOTA FORTUNER===\n");
    else if (category == 4)
        printf("\n===GR(Gazoo Racing)===\n");
    for (model = 1; loadCarData(category, model, &data); model++) {
        if (category == 3 && model == 5)
            printf("\n===TOYOTA HILUX===\n");
        printf("%d.%s\n", model, data.menuName);
    }
}
void getcategory(int category, char selectedcategory[]) {
    switch (category) {
    case 1:
        strcpy(selectedcategory, "Compact Sedan");
        break;
    case 2:
        strcpy(selectedcategory, "Sedan");
        break;
    case 3:
        strcpy(selectedcategory, "SUV");
        break;
    case 4:
        strcpy(selectedcategory, "GR (Gazoo Racing)");
        break;
    default:
        strcpy(selectedcategory, "Invalid Category");
        break;
    }
}
void getstatus(int status, char text[]) {
    if (status == AVAILABLE)
        strcpy(text, "Available");
    else if (status == BOOKED)
        strcpy(text, "Booked");
    else
        strcpy(text, "Sold");
}
void getbookingstatus(int status, char text[]) {
    if (status == ACTIVE)
        strcpy(text, "Booked");
    else if (status == COMPLETED)
        strcpy(text, "Sold");
    else
        strcpy(text, "Cancelled");
}
int getModelCount(int category) {
    struct CarData data;
    int model = 0;
    while (loadCarData(category, model + 1, &data))
        model++;
    return model;
}
void getmodel(int category, int model, char selectedmodel[]) {
    struct CarData data;
    if (loadCarData(category, model, &data))
        strcpy(selectedmodel, data.name);
    else
        strcpy(selectedmodel, "Invalid Model");
}
int getCarPrice(int category, int model) {
    struct CarData data;
    if (loadCarData(category, model, &data))
        return data.price;
    return 0;
}
int colorCount(int category, int model) {
    struct CarData data;
    if (loadCarData(category, model, &data))
        return data.colorCount;
    return 0;
}
void showColors(int category, int model) {
    struct CarData data;
    int i;
    if (!loadCarData(category, model, &data))
        return;
    printf("Car Colors:\n");
    for (i = 0; i < data.colorCount; i++)
        printf("%d.%s\n", i + 1, data.colors[i]);
}
void getcolor(int category, int model, int color, char selectedcolor[]) {
    struct CarData data;
    if (!loadCarData(category, model, &data) || color < 1 || color > data.colorCount)
        strcpy(selectedcolor, "Invalid Color");
    else
        strcpy(selectedcolor, data.colors[color - 1]);
}
void showSpecs(int category, int model) {
    struct CarData data;
    if (!loadCarData(category, model, &data))
        return;
    printf("Car Specifications:\n");
    printf("Engine: %s\nEngine Displacement: %s\nMaximum Power: %s\nMaximum Torque: %s\nTransmission: %s\nDrive Type: %s\nFuel Type: %s\nSeating Capacity: %d\nFuel Tank: %s\nGround Clearance: %s\n", data.specs[0], data.specs[1], data.specs[2], data.specs[3], data.specs[4], data.specs[5], data.specs[6], data.seats, data.specs[8], data.specs[9]);
}
void showFeatures(int category, int model) {
    struct CarData data;
    char *labels[22] = {"Keyless Entry", "Sunroof", "Airbags", "Speakers", "Smart Entry", "Power Windows", "Anti Theft Alarm", "Defogger", "Rear Wipers", "Led Display", "Rear Parking Camera", "Front Parking Camera", "Rear Parking Sensors", "Hill Assisst Control", "Side Mirror With Indicators", "Daytime Running Lamps", "Climate Control", "Alloy Rims", "Push Start", "Auto Retractable Side Mirrors", "Vehicle Stability Control", "Down Hill Assisst Control"};
    int i;
    if (!loadCarData(category, model, &data))
        return;
    printf("Car Features:\n");
    for (i = 0; i < 22; i++)
        printf("%s: %s\n", labels[i], data.features[i]);
}
int getNextID(char filename[], int recordSize) {
    FILE *fp;
    int id, maxID = 0;
    fp = fopen(filename, "rb");
    if (fp == NULL)
        return 1;
    while (fread(&id, sizeof(int), 1, fp) == 1) {
        if (id > maxID)
            maxID = id;
        fseek(fp, (long)(recordSize - sizeof(int)), SEEK_CUR);
    }
    fclose(fp);
    return maxID + 1;
}
int loadCar(int carID, struct Car *selectedCar) {
    FILE *fp;
    struct Car car;
    fp = fopen("cars.dat", "rb");
    if (fp == NULL)
        return 0;
    while (fread(&car, sizeof(struct Car), 1, fp) == 1) {
        if (car.carID == carID) {
            *selectedCar = car;
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}
int saveCar(struct Car updatedCar) {
    FILE *fp;
    struct Car car;
    fp = fopen("cars.dat", "rb+");
    if (fp == NULL)
        return 0;
    while (fread(&car, sizeof(struct Car), 1, fp) == 1) {
        if (car.carID == updatedCar.carID) {
            fseek(fp, -(long)sizeof(struct Car), SEEK_CUR);
            fwrite(&updatedCar, sizeof(struct Car), 1, fp);
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}
int reserveCarByID(int carID) {
    struct Car car;
    if (loadCar(carID, &car) == 0)
        return 0;
    if (car.status != AVAILABLE)
        return 0;
    car.status = BOOKED;
    return saveCar(car);
}
int countStock(int category, int model) {
    FILE *fp;
    struct Car car;
    int count = 0;
    fp = fopen("cars.dat", "rb");
    if (fp == NULL)
        return 0;
    while (fread(&car, sizeof(struct Car), 1, fp) == 1)
        if (car.category == category && car.model == model && car.status == AVAILABLE)
            count++;
    fclose(fp);
    return count;
}
int countColorStock(int category, int model, char color[]) {
    FILE *fp;
    struct Car car;
    int count = 0;
    fp = fopen("cars.dat", "rb");
    if (fp == NULL)
        return 0;
    while (fread(&car, sizeof(struct Car), 1, fp) == 1)
        if (car.category == category && car.model == model && car.status == AVAILABLE && strcmp(car.color, color) == 0)
            count++;
    fclose(fp);
    return count;
}
int findAvailableCar(int category, int model, char color[], struct Car *selectedCar) {
    FILE *fp;
    struct Car car;
    fp = fopen("cars.dat", "rb");
    if (fp == NULL)
        return 0;
    while (fread(&car, sizeof(struct Car), 1, fp) == 1) {
        if (car.category == category && car.model == model && car.status == AVAILABLE && strcmp(car.color, color) == 0) {
            *selectedCar = car;
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}
void setBookingStatus(int carID, int newStatus) {
    FILE *fp;
    struct Booking booking;
    fp = fopen("bookings.dat", "rb+");
    if (fp == NULL)
        return;
    while (fread(&booking, sizeof(struct Booking), 1, fp) == 1) {
        if (booking.carID == carID && booking.status == ACTIVE) {
            booking.status = newStatus;
            fseek(fp, -(long)sizeof(struct Booking), SEEK_CUR);
            fwrite(&booking, sizeof(struct Booking), 1, fp);
            fseek(fp, 0, SEEK_CUR);
        }
    }
    fclose(fp);
}
void initializeInventory() {
    FILE *fp;
    struct Car car;
    struct CarData data;
    int category, model, unit, nextID = 1, modelCount = 0, totalModels = 0;
    long fileSize;

    for (category = 1; category <= 4; category++) {
        modelCount = 0;
        for (model = 1; loadCarData(category, model, &data); model++) {
            if (data.price <= 0 || data.initialStock <= 0 || data.colorCount <= 0) {
                printf("Car data is incomplete for category %d, model %d.\n", category, model);
                return;
            }
            modelCount++;
            totalModels++;
        }
        if (modelCount == 0) {
            printf("Unable to load car data for category %d. Make sure car_data.txt is in the program folder.\n", category);
            return;
        }
    }

    if (totalModels == 0) {
        printf("No car models were found in car_data.txt.\n");
        return;
    }

    fp = fopen("cars.dat", "rb");
    if (fp != NULL) {
        if (fseek(fp, 0, SEEK_END) != 0) {
            fclose(fp);
            printf("Unable to check cars.dat.\n");
            return;
        }
        fileSize = ftell(fp);
        fclose(fp);
        if (fileSize > 0) {
            if (fileSize % (long)sizeof(struct Car) != 0) {
                printf("cars.dat is damaged or belongs to a different version. Back it up before replacing it.\n");
                return;
            }
            return;
        }
    }

    fp = fopen("cars.dat", "wb");
    if (fp == NULL) {
        printf("Unable to create cars.dat. Run the program from a folder where you have write permission.\n");
        return;
    }

    for (category = 1; category <= 4; category++) {
        for (model = 1; loadCarData(category, model, &data); model++) {
            for (unit = 0; unit < data.initialStock; unit++) {
                car.carID = nextID++;
                car.category = category;
                car.model = model;
                strcpy(car.carName, data.name);
                strcpy(car.color, data.colors[unit % data.colorCount]);
                car.sellingPrice = data.price;
                car.purchaseCost = data.price - data.price / 10;
                car.status = AVAILABLE;
                if (fwrite(&car, sizeof(struct Car), 1, fp) != 1) {
                    fclose(fp);
                    remove("cars.dat");
                    printf("Unable to write the initial inventory to cars.dat.\n");
                    return;
                }
            }
        }
    }

    if (fclose(fp) != 0) {
        remove("cars.dat");
        printf("Unable to finish creating cars.dat.\n");
        return;
    }
    printf("Initial inventory created successfully: %d models, %d cars.\n", totalModels, nextID - 1);
}
void showAllAvailableCars() {
    FILE *fp;
    struct Car car;
    int found = 0;
    printf("\nCURRENT SHOWROOM AVAILABILITY\n");
    printf("%-6s %-46s %-24s %-12s\n", "ID", "MODEL", "COLOUR", "PRICE");
    fp = fopen("cars.dat", "rb");
    if (fp != NULL) {
        while (fread(&car, sizeof(struct Car), 1, fp) == 1) {
            if (car.status == AVAILABLE) {
                printf("%-6d %-46s %-24s %-12d\n", car.carID, car.carName, car.color, car.sellingPrice);
                found++;
            }
        }
        fclose(fp);
    }
    if (found == 0)
        printf("No cars are currently available in the showroom.\n");
}
int showNewModels(int category) {
    FILE *fp;
    struct Car car;
    int found = 0;
    printf("\n===== NEWLY ADDED MODELS =====\n");
    fp = fopen("cars.dat", "rb");
    if (fp != NULL) {
        while (fread(&car, sizeof(struct Car), 1, fp) == 1) {
            if (car.model == 0 && car.category == category && car.status == AVAILABLE) {
                printf("Car ID: %d | %s | %s | Price: %d\n", car.carID, car.carName, car.color, car.sellingPrice);
                found++;
            }
        }
        fclose(fp);
    }
    if (found == 0)
        printf("No newly added models are available in this category.\n");
    return found;
}
int pickNewModel(int category, struct Car *selectedCar) {
    int id;
    if (showNewModels(category) == 0)
        return 0;
    printf("Enter Car ID (0 to go back): ");
    id = readNumber();
    if (id == 0)
        return 0;
    if (loadCar(id, selectedCar) == 0 || selectedCar->model != 0 || selectedCar->category != category || selectedCar->status != AVAILABLE) {
        printf("Invalid Car ID.\n");
        return 0;
    }
    return 1;
}
void carMenu(int category, int model) {
    char name[100];
    int choice;
    getmodel(category, model, name);
    do {
        printf("\n%s\n", name);
        printf("1.Car Colors:\n" "2.Car Specifications:\n" "3.Car Features:\n" "4.Price:\n" "5.Back:\n" "What Do You Want?\n");
        choice = readNumber();
        switch (choice) {
        case 1:
            showColors(category, model);
            break;
        case 2:
            showSpecs(category, model);
            break;
        case 3:
            showFeatures(category, model);
            break;
        case 4:
            printf("Price: PKR %d\n", getCarPrice(category, model));
            printf("Cars in stock: %d\n", countStock(category, model));
            break;
        case 5:
            break;
        default:
            printf("Invalid choice, please try again.\n");
        }
    } while (choice != 5);
}
void browseCatalogue(int category) {
    int model;
    do {
        showModels(category);
        printf("\nEnter Model Number (0 to go back): ");
        model = readNumber();
        if (model != 0) {
            if (getCarPrice(category, model) == 0)
                printf("Invalid Model!\n");
            else
                carMenu(category, model);
        }
    } while (model != 0);
}
void browseNewModels(int category) {
    int id;
    struct Car car;
    do {
        if (showNewModels(category) == 0)
            return;
        printf("Enter Car ID to view (0 to go back): ");
        id = readNumber();
        if (id != 0) {
            if (loadCar(id, &car) == 1 && car.model == 0 && car.category == category && car.status == AVAILABLE) {
                printf("\nCar ID: %d\n", car.carID);
                printf("Model: %s\n", car.carName);
                printf("Color: %s\n", car.color);
                printf("Price: PKR %d\n", car.sellingPrice);
            }
            else
                printf("Invalid Car ID.\n");
        }
    } while (id != 0);
}
void viewCars() {
    int category, choice;
    do {
        printf("\n===== VIEW CARS =====");
        carcategory();
        printf("5.Show All Available Cars\n" "0.Back\n" "Enter Your Choice: ");
        category = readNumber();
        if (category >= 1 && category <= 4) {
            do {
                printf("\n1.Catalogue Models\n2.Newly Added Models\n0.Back\n" "Enter Your Choice: ");
                choice = readNumber();
                if (choice == 1)
                    browseCatalogue(category);
                else if (choice == 2)
                    browseNewModels(category);
                else if (choice != 0)
                    printf("Invalid choice, please try again.\n");
            } while (choice != 0);
        }
        else if (category == 5)
            showAllAvailableCars();
        else if (category != 0)
            printf("Invalid choice, please try again.\n");
    } while (category != 0);
}
int chooseCar(int *category, int *model, struct Car *car) {
    int choice;
    while (1) {
        carcategory();
        printf("0.Back\n" "Enter Car Category: ");
        *category = readNumber();
        if (*category == 0)
            return 0;
        if (*category < 1 || *category > 4) {
            printf("Invalid Category!\n");
            continue;
        }
        printf("\n1.Catalogue Models\n2.Newly Added Models\n0.Back\n" "Enter Your Choice: ");
        choice = readNumber();
        if (choice == 1) {
            showModels(*category);
            printf("\nEnter Model Number (0 to go back): ");
            *model = readNumber();
            if (*model != 0 && getCarPrice(*category, *model) > 0)
                return 1;
            if (*model != 0)
                printf("Invalid Model!\n");
        }
        else if (choice == 2) {
            if (pickNewModel(*category, car) == 1)
                return 2;
        }
        else if (choice != 0)
            printf("Invalid choice, please try again.\n");
    }
}
void bookTestDrive() {
    int category, model, result, confirm;
    struct Car car;
    struct TestDrive td;
    char categoryname[50];
    FILE *fp;
    printf("\nBook Test Drive:\n");
    result = chooseCar(&category, &model, &car);
    if (result == 0)
        return;
    if (result == 1)
        getmodel(category, model, td.carName);
    else
        strcpy(td.carName, car.carName);
    getcategory(category, categoryname);
    printf("\n===== TEST DRIVE SELECTION =====\n");
    printf("Car Category: %s\n", categoryname);
    printf("Car Model: %s\n", td.carName);
    printf("Is Your Test Drive Booking Confirm\n" "1.Yes\n2.No\n");
    confirm = readNumber();
    if (confirm != 1) {
        printf("Thankyou For Visiting\n");
        return;
    }
    printf("Enter Your Name\n");
    scanf(" %49[^\n]", td.name);
    printf("Enter Your Phone Number\n");
    scanf(" %19[^\n]", td.phone);
    printf("Enter Your City\n");
    scanf(" %49[^\n]", td.city);
    printf("Enter Preferred Date (DD/MM/YYYY)\n");
    scanf(" %19[^\n]", td.date);
    printf("Enter Preferred Time (e.g. 3:00 PM)\n");
    scanf(" %19[^\n]", td.time);
    td.driveID = getNextID("testdrives.dat", sizeof(struct TestDrive));
    fp = fopen("testdrives.dat", "ab");
    if (fp == NULL) {
        printf("Unable to save the test drive booking.\n");
        return;
    }
    fwrite(&td, sizeof(struct TestDrive), 1, fp);
    fclose(fp);
    printf("\n===== TEST DRIVE BOOKING SUMMARY =====\n");
    printf("Booking ID: %d\n", td.driveID);
    printf("Car Category: %s\n", categoryname);
    printf("Car Model: %s\n", td.carName);
    printf("Name: %s\n", td.name);
    printf("Contact: %s\n", td.phone);
    printf("City: %s\n", td.city);
    printf("Date: %s\n", td.date);
    printf("Time: %s\n", td.time);
    printf("TEST DRIVE BOOKED\n");
}
void printBooking(struct Booking b) {
    char status[20];
    getbookingstatus(b.status, status);
    printf("\n========== BOOKING #%d ==========\n", b.bookingID);
    printf("Status: %s\n", status);
    printf("Car ID: %d\n", b.carID);
    printf("Car: %s\n", b.carName);
    printf("Color: %s\n", b.color);
    printf("Name: %s\n", b.name);
    printf("Contact: %s\n", b.phone);
    printf("CNIC: %s\n", b.cnic);
    printf("City: %s\n", b.city);
    printf("Address: %s\n", b.address);
    printf("Date: %s\n", b.date);
    printf("Time: %s\n", b.time);
    if (b.filer == 1)
        printf("Filer: Yes\n");
    else
        printf("Filer: No\n");
    printf("Car Price: Rs. %d\n", b.price);
    printf("Tax Amount: Rs. %.2f\n", b.taxAmount);
    printf("Total Price After Tax: Rs. %.2f\n", b.totalPrice);
    if (b.installments == 1) {
        printf("Payment: Installments\n");
        printf("Interest Rate: %.0f%%\n", b.interestRate * 100);
        printf("Down Payment (30%%): Rs. %.2f\n", b.downPayment);
        printf("Remaining Amount: Rs. %.2f\n", b.remaining);
        printf("Total Amount After Interest: Rs. %.2f\n", b.totalAmount);
        printf("Duration: %d Months\n", b.months);
        printf("Monthly Installment: Rs. %.2f\n", b.monthly);
    }
    else
        printf("Payment: Full Payment\n");
}
void bookCar() {
    int category, model, result, i, color, total, stock, confirm, choice, selected;
    struct Car car;
    struct Booking b;
    char categoryname[50];
    char colorname[50];
    double taxrate;
    FILE *fp;
    printf("\nBook Car:\n");
    result = chooseCar(&category, &model, &car);
    if (result == 0)
        return;
    if (result == 1) {
        total = colorCount(category, model);
        selected = 0;
        while (selected == 0) {
            printf("\nCar Colors:\n");
            for (i = 1; i <= total; i++) {
                getcolor(category, model, i, colorname);
                stock = countColorStock(category, model, colorname);
                printf("%d.%s (In stock: %d)\n", i, colorname, stock);
            }
            printf("0.Back\n" "Enter Color Number: ");
            color = readNumber();
            if (color == 0)
                return;
            getcolor(category, model, color, colorname);
            if (strcmp(colorname, "Invalid Color") == 0)
                printf("Invalid Color!\n");
            else if (findAvailableCar(category, model, colorname, &car) == 0)
                printf("This color is out of stock, please choose another.\n");
            else
                selected = 1;
        }
    }
    getcategory(category, categoryname);
    printf("\n===== SELECTION SUMMARY =====\n");
    printf("Car Category: %s\n", categoryname);
    printf("Car Model: %s\n", car.carName);
    printf("Selected Color: %s\n", car.color);
    printf("Price: PKR %d\n", car.sellingPrice);
    printf("Is Your Booking Confirm\n" "1.Yes\n2.No\n");
    confirm = readNumber();
    if (confirm != 1) {
        printf("Thankyou For Visiting\n");
        return;
    }
    printf("Enter Your Name\n");
    scanf(" %49[^\n]", b.name);
    printf("Enter Your Phone Number (03XX-XXXXXXX)\n");
    scanf(" %19[^\n]", b.phone);
    printf("Enter Your CNIC (42XXX-XXXXXXX-X)\n");
    scanf(" %19[^\n]", b.cnic);
    printf("Enter Your City\n");
    scanf(" %49[^\n]", b.city);
    printf("Enter Your Address\n");
    scanf(" %99[^\n]", b.address);
    printf("Enter Preferred Date (DD/MM/YYYY)\n");
    scanf(" %19[^\n]", b.date);
    printf("Enter Preferred Time (e.g. 3:00 PM)\n");
    scanf(" %19[^\n]", b.time);
    printf("Are You Filer\n" "1. Yes\n2. No\n");
    choice = readNumber();
    while (choice != 1 && choice != 2) {
        printf("Invalid Choice, enter 1 or 2: ");
        choice = readNumber();
    }
    if (choice == 1) {
        b.filer = 1;
        taxrate = 0.10;
    }
    else {
        b.filer = 0;
        taxrate = 0.18;
    }
    b.price = car.sellingPrice;
    b.taxAmount = b.price * taxrate;
    b.totalPrice = b.price + b.taxAmount;
    b.installments = 0;
    b.months = 0;
    b.interestRate = 0;
    b.downPayment = 0;
    b.remaining = 0;
    b.totalAmount = 0;
    b.monthly = 0;
    printf("\nDo you want to buy the car on installments?\n" "1. Yes\n2. No\n");
    choice = readNumber();
    while (choice != 1 && choice != 2) {
        printf("Invalid Choice, enter 1 or 2: ");
        choice = readNumber();
    }
    if (choice == 1) {
        b.installments = 1;
        printf("\nSelect Installment Duration:\n" "1. 12 Months - No Interest\n" "2. 24 Months - 10%% Interest\n" "3. 36 Months - 15%% Interest\n" "Enter Your Choice: ");
        choice = readNumber();
        while (choice < 1 || choice > 3) {
            printf("Invalid Choice, enter 1, 2 or 3: ");
            choice = readNumber();
        }
        if (choice == 1) {
            b.months = 12;
            b.interestRate = 0;
        }
        else if (choice == 2) {
            b.months = 24;
            b.interestRate = 0.10;
        }
        else {
            b.months = 36;
            b.interestRate = 0.15;
        }
        b.downPayment = b.totalPrice * 0.30;
        b.remaining = b.totalPrice - b.downPayment;
        b.totalAmount = b.remaining + b.remaining * b.interestRate;
        b.monthly = b.totalAmount / b.months;
    }
    else
        printf("You selected full payment.\n");
    if (reserveCarByID(car.carID) == 0) {
        printf("Sorry, this car is no longer available.\n");
        return;
    }
    b.bookingID = getNextID("bookings.dat", sizeof(struct Booking));
    b.carID = car.carID;
    strcpy(b.carName, car.carName);
    strcpy(b.color, car.color);
    b.status = ACTIVE;
    fp = fopen("bookings.dat", "ab");
    if (fp == NULL) {
        printf("Unable to save the booking.\n");
        return;
    }
    fwrite(&b, sizeof(struct Booking), 1, fp);
    fclose(fp);
    printf("\n===== BOOKING SUMMARY =====");
    printBooking(b);
    printf("\nBOOKING CONFIRMED - CAR STATUS IS BOOKED\n");
}
void bookService() {
    struct Service s;
    int choice, confirm, rate;
    FILE *fp;
    printf("\n====================================\n" "          BOOK CAR SERVICE\n" "====================================\n" "\n==== Available Individual Services ====\n" "1. Oil Change - Rs. 5000\n" "2. Maintenance - Rs. 8000\n" "3. Car Wash - Rs. 2000\n" "4. Inspection - Rs. 7000\n" "\n==== Available Service Packages ====\n" "5. Basic Package - Rs. 6500\n" "   Oil Change, Car Wash\n" "6. Standard Package - Rs. 10500\n" "   Oil Change, Car Wash, Engine Tuning\n" "7. Premium Package - Rs. 13000\n" "   Oil Change, Car Wash, Engine Tuning, AC Service\n" "0. Back\n" "\nEnter your choice (0-7): ");
    choice = readNumber();
    switch (choice) {
    case 0:
        return;
    case 1:
        rate = 5000;
        strcpy(s.serviceName, "Oil Change");
        break;
    case 2:
        rate = 8000;
        strcpy(s.serviceName, "Maintenance");
        break;
    case 3:
        rate = 2000;
        strcpy(s.serviceName, "Car Wash");
        break;
    case 4:
        rate = 7000;
        strcpy(s.serviceName, "Inspection");
        break;
    case 5:
        rate = 6500;
        strcpy(s.serviceName, "Basic Package");
        break;
    case 6:
        rate = 10500;
        strcpy(s.serviceName, "Standard Package");
        break;
    case 7:
        rate = 13000;
        strcpy(s.serviceName, "Premium Package");
        break;
    default:
        printf("\nInvalid service choice!\n");
        return;
    }
    s.charge = rate;
    printf("\nEnter Customer Name: ");
    scanf(" %49[^\n]", s.name);
    printf("Enter Phone Number: ");
    scanf(" %19[^\n]", s.phone);
    printf("Enter Car Model: ");
    scanf(" %99[^\n]", s.carModel);
    printf("Enter Car Registration Number: ");
    scanf(" %29[^\n]", s.registration);
    printf("\n========== SERVICE SUMMARY ==========\n");
    printf("Customer Name: %s\n", s.name);
    printf("Phone Number: %s\n", s.phone);
    printf("Car Model: %s\n", s.carModel);
    printf("Registration Number: %s\n", s.registration);
    printf("Selected Service: %s\n", s.serviceName);
    printf("Service Charges: Rs. %d\n", s.charge);
    printf("\nConfirm Service Booking?\n" "1. Confirm Booking\n" "2. Cancel Booking\n" "Enter choice: ");
    confirm = readNumber();
    if (confirm == 1) {
        s.serviceID = getNextID("services.dat", sizeof(struct Service));
        fp = fopen("services.dat", "ab");
        if (fp == NULL) {
            printf("Unable to save the service booking.\n");
            return;
        }
        fwrite(&s, sizeof(struct Service), 1, fp);
        fclose(fp);
        printf("\n====================================\n" "       SERVICE BOOKING CONFIRMED\n" "====================================\n");
        printf("Booking ID: %d\n", s.serviceID);
        printf("Customer: %s\n", s.name);
        printf("Car: %s\n", s.carModel);
        printf("Registration: %s\n", s.registration);
        printf("Service: %s\n", s.serviceName);
        printf("Total Bill: Rs. %d\n", s.charge);
        printf("\nPlease visit our showroom for service.\n");
    }
    else
        printf("\nService booking cancelled.\n");
}
void customerPortal() {
    int choice;
    do {
        printf("\nWelcome To Showroom:\n" "1.View Cars:\n" "2.Book Test Drive :\n" "3.Book Cars:\n" "4.Book Service:\n" "5.Back To Main Menu:\n" "Enter your choice:\n");
        choice = readNumber();
        switch (choice) {
        case 1:
            viewCars();
            break;
        case 2:
            bookTestDrive();
            break;
        case 3:
            bookCar();
            break;
        case 4:
            bookService();
            break;
        case 5:
            printf("Thank You For Visiting:\n");
            break;
        default:
            printf("Invalid choice, please try again.\n");
        }
    } while (choice != 5);
}
void viewCarsByStatus(int wantedStatus) {
    FILE *fp;
    struct Car car;
    char status[20];
    int found = 0;
    fp = fopen("cars.dat", "rb");
    if (fp == NULL) {
        printf("No inventory found. Add cars first.\n");
        return;
    }
    printf("\n%-6s %-46s %-24s %-10s\n", "ID", "MODEL", "COLOR", "STATUS");
    while (fread(&car, sizeof(struct Car), 1, fp) == 1) {
        if (car.status == wantedStatus) {
            getstatus(car.status, status);
            printf("%-6d %-46s %-24s %-10s\n", car.carID, car.carName, car.color, status);
            found++;
        }
    }
    if (found == 0)
        printf("No cars in this status.\n");
    fclose(fp);
}
int listBookings(int onlyActive) {
    FILE *fp;
    struct Booking b;
    char status[20];
    int found = 0;
    printf("\n%-5s %-6s %-30s %-18s %-14s %-11s %-10s\n", "ID", "CAR ID", "CAR", "CUSTOMER", "PHONE", "DATE", "STATUS");
    fp = fopen("bookings.dat", "rb");
    if (fp != NULL) {
        while (fread(&b, sizeof(struct Booking), 1, fp) == 1) {
            if (onlyActive == 1 && b.status != ACTIVE)
                continue;
            getbookingstatus(b.status, status);
            printf("%-5d %-6d %-30.30s %-18.18s %-14.14s %-11.11s %-10s\n", b.bookingID, b.carID, b.carName, b.name, b.phone, b.date, status);
            found++;
        }
        fclose(fp);
    }
    if (found == 0)
        printf("No bookings found.\n");
    return found;
}
void viewBookings() {
    FILE *fp;
    struct Booking b;
    int id, found;
    printf("\n===== CUSTOMER CAR BOOKINGS =====\n");
    if (listBookings(0) == 0)
        return;
    do {
        printf("\nEnter Booking ID for full details (0 to go back): ");
        id = readNumber();
        if (id != 0) {
            found = 0;
            fp = fopen("bookings.dat", "rb");
            if (fp != NULL) {
                while (fread(&b, sizeof(struct Booking), 1, fp) == 1) {
                    if (b.bookingID == id) {
                        printBooking(b);
                        found = 1;
                        break;
                    }
                }
                fclose(fp);
            }
            if (found == 0)
                printf("Booking ID not found.\n");
        }
    } while (id != 0);
}
void viewTestDrives() {
    FILE *fp;
    struct TestDrive td;
    int found = 0;
    printf("\n===== TEST DRIVE REQUESTS =====\n");
    printf("%-5s %-44s %-18s %-14s %-12s %-11s %-9s\n", "ID", "CAR", "CUSTOMER", "PHONE", "CITY", "DATE", "TIME");
    fp = fopen("testdrives.dat", "rb");
    if (fp != NULL) {
        while (fread(&td, sizeof(struct TestDrive), 1, fp) == 1) {
            printf("%-5d %-44.44s %-18.18s %-14.14s %-12.12s %-11.11s %-9.9s\n", td.driveID, td.carName, td.name, td.phone, td.city, td.date, td.time);
            found++;
        }
        fclose(fp);
    }
    if (found == 0)
        printf("No test drive requests found.\n");
}
void viewServices() {
    FILE *fp;
    struct Service s;
    int found = 0;
    printf("\n===== SERVICE BOOKINGS =====\n");
    printf("%-5s %-18s %-14s %-28s %-14s %-18s %-8s\n", "ID", "CUSTOMER", "PHONE", "CAR", "REGISTRATION", "SERVICE", "CHARGE");
    fp = fopen("services.dat", "rb");
    if (fp != NULL) {
        while (fread(&s, sizeof(struct Service), 1, fp) == 1) {
            printf("%-5d %-18.18s %-14.14s %-28.28s %-14.14s %-18.18s %-8d\n", s.serviceID, s.name, s.phone, s.carModel, s.registration, s.serviceName, s.charge);
            found++;
        }
        fclose(fp);
    }
    if (found == 0)
        printf("No service bookings found.\n");
}
void inventoryReport() {
    FILE *fp;
    struct Car car;
    int category, model, total, available, booked, sold, customFound;
    char categoryname[50];
    char modelname[100];
    char status[20];
    printf("\n===============================================================================================\n" "                                      INVENTORY REPORT\n" "===============================================================================================\n");
    for (category = 1; category <= 4; category++) {
        getcategory(category, categoryname);
        printf("\nCATEGORY: %s\n", categoryname);
        printf("%-46s %-12s %-6s %-10s %-7s %-5s\n", "MODEL", "PRICE", "TOTAL", "AVAILABLE", "BOOKED", "SOLD");
        for (model = 1; model <= getModelCount(category); model++) {
            getmodel(category, model, modelname);
            total = 0;
            available = 0;
            booked = 0;
            sold = 0;
            fp = fopen("cars.dat", "rb");
            if (fp != NULL) {
                while (fread(&car, sizeof(struct Car), 1, fp) == 1) {
                    if (car.category == category && car.model == model) {
                        total++;
                        if (car.status == AVAILABLE)
                            available++;
                        else if (car.status == BOOKED)
                            booked++;
                        else
                            sold++;
                    }
                }
                fclose(fp);
            }
            printf("%-46s %-12d %-6d %-10d %-7d %-5d\n", modelname, getCarPrice(category, model), total, available, booked, sold);
        }
    }
    printf("\nNEW MODELS ADDED BY OWNER\n");
    customFound = 0;
    fp = fopen("cars.dat", "rb");
    if (fp != NULL) {
        printf("%-6s %-18s %-30s %-20s %-10s\n", "ID", "CATEGORY", "MODEL", "COLOUR", "STATUS");
        while (fread(&car, sizeof(struct Car), 1, fp) == 1) {
            if (car.model == 0) {
                getcategory(car.category, categoryname);
                getstatus(car.status, status);
                printf("%-6d %-18s %-30s %-20s %-10s\n", car.carID, categoryname, car.carName, car.color, status);
                customFound++;
            }
        }
        fclose(fp);
    }
    if (customFound == 0)
        printf("No new models have been added.\n");
    printf("\nCURRENTLY BOOKED CARS (CUSTOMER BOOKINGS)\n");
    listBookings(1);
    printf("\nACTUAL INVENTORY DETAILS\n");
    fp = fopen("cars.dat", "rb");
    if (fp == NULL)
        printf("No cars have been added to the inventory yet.\n");
    else {
        printf("%-6s %-18s %-46s %-24s %-12s %-10s\n", "ID", "CATEGORY", "MODEL", "COLOUR", "PRICE", "STATUS");
        while (fread(&car, sizeof(struct Car), 1, fp) == 1) {
            getcategory(car.category, categoryname);
            getstatus(car.status, status);
            printf("%-6d %-18s %-46s %-24s %-12d %-10s\n", car.carID, categoryname, car.carName, car.color, car.sellingPrice, status);
        }
        fclose(fp);
    }
    printf("\n===============================================================================================\n" "                                         END OF INVENTORY REPORT\n" "===============================================================================================\n");
}
void addCars() {
    FILE *fp;
    struct Car car;
    int total, i, modelChoice, color;
    printf("How many cars do you want to add? ");
    total = readNumber();
    if (total <= 0) {
        printf("Invalid quantity.\n");
        return;
    }
    for (i = 0; i < total; i++) {
        printf("\n--- Enter details for car %d ---\n", i + 1);
        carcategory();
        printf("Enter category number: ");
        car.category = readNumber();
        while (car.category < 1 || car.category > 4) {
            printf("Invalid category, enter again: ");
            car.category = readNumber();
        }
        printf("\n1. Add Existing Model\n" "2. Add Completely New Model\n" "Choose model type: ");
        modelChoice = readNumber();
        while (modelChoice != 1 && modelChoice != 2) {
            printf("Invalid choice, enter 1 or 2: ");
            modelChoice = readNumber();
        }
        if (modelChoice == 1) {
            showModels(car.category);
            printf("Enter model number: ");
            car.model = readNumber();
            while (car.model < 1 || car.model > getModelCount(car.category)) {
                printf("Invalid model, enter again: ");
                car.model = readNumber();
            }
            getmodel(car.category, car.model, car.carName);
            showColors(car.category, car.model);
            printf("Enter color number: ");
            color = readNumber();
            while (color < 1 || color > colorCount(car.category, car.model)) {
                printf("Invalid color, enter again: ");
                color = readNumber();
            }
            getcolor(car.category, car.model, color, car.color);
        }
        else {
            car.model = 0;
            printf("Enter new car model name: ");
            scanf(" %99[^\n]", car.carName);
            printf("Enter available colour: ");
            scanf(" %49[^\n]", car.color);
        }
        printf("Enter showroom purchase cost (Rs.): ");
        car.purchaseCost = readNumber();
        while (car.purchaseCost <= 0) {
            printf("Cost must be greater than zero, enter again: ");
            car.purchaseCost = readNumber();
        }
        printf("Enter selling price (Rs.): ");
        car.sellingPrice = readNumber();
        while (car.sellingPrice <= 0) {
            printf("Price must be greater than zero, enter again: ");
            car.sellingPrice = readNumber();
        }
        car.status = AVAILABLE;
        car.carID = getNextID("cars.dat", sizeof(struct Car));
        fp = fopen("cars.dat", "ab");
        if (fp == NULL) {
            printf("Unable to open inventory file.\n");
            return;
        }
        fwrite(&car, sizeof(struct Car), 1, fp);
        fclose(fp);
        printf("Car added successfully. ID: %d\n", car.carID);
    }
}
void updateCarStatus() {
    struct Car car;
    int carID, choice;
    char status[20];
    printf("Enter Car ID: ");
    carID = readNumber();
    if (loadCar(carID, &car) == 0) {
        printf("Car ID not found.\n");
        return;
    }
    getstatus(car.status, status);
    printf("Car: %s (%s)\n", car.carName, car.color);
    printf("Current Status: %s\n", status);
    printf("\nSelect New Status:\n" "1. AVAILABLE\n" "2. BOOKED\n" "3. SOLD\n" "Enter choice: ");
    choice = readNumber();
    if (choice < 1 || choice > 3) {
        printf("Invalid choice.\n");
        return;
    }
    if (car.status == BOOKED && choice == SOLD)
        setBookingStatus(car.carID, COMPLETED);
    else if (car.status == BOOKED && choice == AVAILABLE)
        setBookingStatus(car.carID, CANCELLED);
    car.status = choice;
    if (saveCar(car) == 1)
        printf("Car status updated successfully.\n");
    else
        printf("Unable to update the inventory file.\n");
}
void deleteCar() {
    FILE *fp, *temp;
    struct Car car, selectedCar;
    int carID, confirm, writeError = 0, removed = 0;
    printf("\n====================================\n" "           DELETE CAR\n" "====================================\n" "\nAVAILABLE CARS IN SHOWROOM:\n");
    viewCarsByStatus(AVAILABLE);
    printf("\nEnter Car ID you want to delete (0 to cancel): ");
    carID = readNumber();
    if (carID == 0)
        return;
    if (loadCar(carID, &selectedCar) == 0) {
        printf("\nCar ID not found in inventory.\n");
        return;
    }
    if (selectedCar.status != AVAILABLE) {
        printf("\nThis car cannot be deleted.\n");
        if (selectedCar.status == BOOKED)
            printf("Reason: This car is currently BOOKED.\n");
        else
            printf("Reason: This car has already been SOLD.\n");
        printf("Only AVAILABLE cars can be deleted.\n");
        return;
    }
    printf("\n========== CAR DETAILS ==========\n");
    printf("Car ID: %d\n", selectedCar.carID);
    printf("Car Model: %s\n", selectedCar.carName);
    printf("Car Color: %s\n", selectedCar.color);
    printf("Purchase Cost: Rs. %d\n", selectedCar.purchaseCost);
    printf("Selling Price: Rs. %d\n", selectedCar.sellingPrice);
    printf("Status: AVAILABLE\n" "\nAre you sure you want to delete this car?\n" "1. Confirm Delete\n" "2. Cancel\n" "Enter your choice: ");
    confirm = readNumber();
    if (confirm != 1) {
        printf("\nCar deletion cancelled.\n");
        return;
    }
    fp = fopen("cars.dat", "rb");
    temp = fopen("cars_temp.dat", "wb");
    if (fp == NULL || temp == NULL) {
        printf("\nUnable to open the inventory files.\n");
        if (fp != NULL)
            fclose(fp);
        if (temp != NULL)
            fclose(temp);
        return;
    }
    while (fread(&car, sizeof(struct Car), 1, fp) == 1) {
        if (car.carID == carID) {
            removed++;
            continue;
        }
        if (fwrite(&car, sizeof(struct Car), 1, temp) != 1) {
            writeError = 1;
            break;
        }
    }
    fclose(fp);
    fclose(temp);
    if (writeError == 1 || removed != 1) {
        printf("\nError while updating inventory.\n");
        remove("cars_temp.dat");
        return;
    }
    remove("cars_backup.dat");
    if (rename("cars.dat", "cars_backup.dat") != 0) {
        printf("\nUnable to create inventory backup.\n");
        remove("cars_temp.dat");
        return;
    }
    if (rename("cars_temp.dat", "cars.dat") != 0) {
        printf("\nUnable to update inventory file.\n");
        rename("cars_backup.dat", "cars.dat");
        return;
    }
    remove("cars_backup.dat");
    printf("\n====================================\n" "       CAR DELETED SUCCESSFULLY\n" "====================================\n");
    printf("Deleted Car ID: %d\n", selectedCar.carID);
    printf("Deleted Model: %s\n", selectedCar.carName);
    printf("Deleted Color: %s\n", selectedCar.color);
    printf("\nInventory updated successfully.\n");
}
void markCarAsSold() {
    struct Car car;
    int carID, confirm;
    printf("\n====================================\n" "         MARK CAR AS SOLD\n" "====================================\n" "\nAVAILABLE CARS:\n");
    viewCarsByStatus(AVAILABLE);
    printf("\nBOOKED CARS:\n");
    viewCarsByStatus(BOOKED);
    printf("\nEnter Car ID to mark as sold (0 to cancel): ");
    carID = readNumber();
    if (carID == 0)
        return;
    if (loadCar(carID, &car) == 0) {
        printf("Car ID not found.\n");
        return;
    }
    if (car.status == SOLD) {
        printf("This car is already marked as SOLD.\n");
        return;
    }
    printf("\nCar ID: %d\n", car.carID);
    printf("Model: %s\n", car.carName);
    printf("Color: %s\n", car.color);
    printf("Selling Price: Rs.%d\n", car.sellingPrice);
    printf("Mark this car as SOLD?\n1. Yes\n2. No\n" "Enter choice: ");
    confirm = readNumber();
    if (confirm != 1) {
        printf("Operation cancelled.\n");
        return;
    }
    if (car.status == BOOKED)
        setBookingStatus(car.carID, COMPLETED);
    car.status = SOLD;
    if (saveCar(car) == 1) {
        printf("\nCar marked as SOLD successfully.\n");
        printf("Profit on this car: Rs.%d\n", car.sellingPrice - car.purchaseCost);
    }
    else
        printf("Unable to update the inventory file.\n");
}
void addShowroomExpense() {
    FILE *fp;
    struct Expense expense;
    int choice, confirm;
    printf("\n========== ADD SHOWROOM EXPENSE ==========\n" "1. Employee Salaries\n" "2. Electricity and Gas Bills\n" "3. Showroom Rent\n" "4. Car Maintenance\n" "5. Marketing and Advertisement\n" "6. Transportation Expenses\n" "7. Other Expenses\n" "0. Back\n" "\nEnter Expense Category: ");
    choice = readNumber();
    switch (choice) {
    case 0:
        return;
    case 1:
        strcpy(expense.category, "Employee Salaries");
        break;
    case 2:
        strcpy(expense.category, "Electricity and Gas");
        break;
    case 3:
        strcpy(expense.category, "Showroom Rent");
        break;
    case 4:
        strcpy(expense.category, "Car Maintenance");
        break;
    case 5:
        strcpy(expense.category, "Marketing and Advertisement");
        break;
    case 6:
        strcpy(expense.category, "Transportation");
        break;
    case 7:
        strcpy(expense.category, "Other Expenses");
        break;
    default:
        printf("\nInvalid Category!\n");
        return;
    }
    printf("Enter Expense Description: ");
    scanf(" %99[^\n]", expense.description);
    printf("Enter Expense Amount (Rs.): ");
    expense.amount = readNumber();
    if (expense.amount <= 0) {
        printf("\nInvalid Amount! Amount must be greater than zero.\n");
        return;
    }
    printf("Enter Date (DD/MM/YYYY): ");
    scanf(" %19[^\n]", expense.date);
    expense.expenseID = getNextID("expenses.dat", sizeof(struct Expense));
    printf("\n========== EXPENSE DETAILS ==========\n");
    printf("Expense ID: %d\n", expense.expenseID);
    printf("Category: %s\n", expense.category);
    printf("Description: %s\n", expense.description);
    printf("Amount: Rs. %d\n", expense.amount);
    printf("Date: %s\n", expense.date);
    printf("\nConfirm Expense? (1 = Yes / 0 = No): ");
    confirm = readNumber();
    if (confirm == 1) {
        fp = fopen("expenses.dat", "ab");
        if (fp == NULL) {
            printf("\nError opening expense file!\n");
            return;
        }
        fwrite(&expense, sizeof(struct Expense), 1, fp);
        fclose(fp);
        printf("\nExpense Added Successfully!\n");
    }
    else
        printf("\nExpense Addition Cancelled!\n");
}
void financialReport() {
    FILE *fp;
    struct Car car;
    struct Expense exp;
    struct Service s;
    int total = 0, available = 0, booked = 0, sold = 0;
    long long revenue = 0, soldCost = 0, stockValue = 0, totalExpenses = 0, serviceRevenue = 0;
    long long grossProfit, netProfit;
    fp = fopen("cars.dat", "rb");
    if (fp == NULL) {
        printf("\nNo inventory found. Add cars first.\n");
        return;
    }
    while (fread(&car, sizeof(struct Car), 1, fp) == 1) {
        total++;
        if (car.status == SOLD) {
            sold++;
            revenue += car.sellingPrice;
            soldCost += car.purchaseCost;
        }
        else {
            if (car.status == AVAILABLE)
                available++;
            else
                booked++;
            stockValue += car.purchaseCost;
        }
    }
    fclose(fp);
    fp = fopen("expenses.dat", "rb");
    if (fp != NULL) {
        while (fread(&exp, sizeof(struct Expense), 1, fp) == 1)
            totalExpenses += exp.amount;
        fclose(fp);
    }
    fp = fopen("services.dat", "rb");
    if (fp != NULL) {
        while (fread(&s, sizeof(struct Service), 1, fp) == 1)
            serviceRevenue += s.charge;
        fclose(fp);
    }
    grossProfit = revenue - soldCost;
    netProfit = grossProfit + serviceRevenue - totalExpenses;
    printf("\n====================================\n" "         FINANCIAL REPORT\n" "====================================\n");
    printf("Total Cars in Records : %d\n", total);
    printf("Available / Booked / Sold : %d / %d / %d\n", available, booked, sold);
    printf("------------------------------------\n");
    printf("Total Sales Revenue   : Rs.%lld\n", revenue);
    printf("Cost of Sold Cars     : Rs.%lld\n", soldCost);
    printf("Gross Profit          : Rs.%lld\n", grossProfit);
    printf("Service Revenue       : Rs.%lld\n", serviceRevenue);
    printf("Showroom Expenses     : Rs.%lld\n", totalExpenses);
    printf("------------------------------------\n");
    printf("NET PROFIT            : Rs.%lld\n", netProfit);
    printf("====================================\n");
    printf("Value of Unsold Stock (at cost): Rs.%lld\n", stockValue);
}
void ownerPortal() {
    int choice, statusChoice;
    do {
        printf("\n========== SHOWROOM OWNER PORTAL ==========\n" "1. Inventory Report\n" "2. View Car by Status\n" "3. Add Cars\n" "4. Update Car Status\n" "5. Delete Car\n" "6. Mark Car as Sold\n" "7. Add Showroom Expenses\n" "8. Financial Reports\n" "9. View Car Bookings\n" "10. View Test Drive Requests\n" "11. View Service Bookings\n" "12. Exit Owner Portal\n" "Enter choice: ");
        choice = readNumber();
        switch (choice) {
        case 1:
            inventoryReport();
            break;
        case 2:
            printf("\n1. Available\n2. Booked\n3. Sold\n" "Enter status: ");
            statusChoice = readNumber();
            if (statusChoice >= AVAILABLE && statusChoice <= SOLD)
                viewCarsByStatus(statusChoice);
            else
                printf("Invalid status.\n");
            break;
        case 3:
            addCars();
            break;
        case 4:
            updateCarStatus();
            break;
        case 5:
            deleteCar();
            break;
        case 6:
            markCarAsSold();
            break;
        case 7:
            addShowroomExpense();
            break;
        case 8:
            financialReport();
            break;
        case 9:
            viewBookings();
            break;
        case 10:
            viewTestDrives();
            break;
        case 11:
            viewServices();
            break;
        case 12:
            printf("Leaving owner portal.\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 12);
}
void ownerLogin() {
    int password = 12345678, entered, attempts = 0;
    while (attempts < 3) {
        printf("Enter Password: ");
        entered = readNumber();
        if (entered == password) {
            printf("Access Granted\n");
            ownerPortal();
            return;
        }
        attempts++;
        if (attempts < 3)
            printf("Incorrect Password, Try Again\n");
    }
    printf("Access Denied. Maximum attempts exceeded.\n");
}
int main() {
    int choice;
    initializeInventory();
    do {
        printf("\n====================================\n" "\nWELCOME TO TOYOTA PAKISTAN\n" "\n====================================\n" "SELECT FROM THE GIVEN OPTIONS\n" "1. Showroom Owner\n" "2. Customer\n" "3. Exit\n" "Enter choice:\n");
        choice = readNumber();
        switch (choice) {
        case 1:
            ownerLogin();
            break;
        case 2:
            customerPortal();
            break;
        case 3:
            printf("THANKS FOR VISITING\n");
            break;
        default:
            printf("Invalid choice, please try again.\n");
        }
    } while (choice != 3);
    return 0;
}