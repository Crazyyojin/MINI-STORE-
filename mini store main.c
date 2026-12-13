#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define STORE_NAME      "MINI STORE"
#define INVENTORY_FILE  "Inventory.txt"
#define RECEIPT_FILE    "Receipt.txt"
#define CAT_COUNT       8
#define PAY_COUNT       3
#define LOW_STOCK       5
#define OTP_ATTEMPTS    3
#define BOLD            "\033[1m"
#define RESET           "\033[0m"
#define DEFAULT_COUNT   ((int)(sizeof(defaults) / sizeof(defaults[0])))

typedef enum {
    VIEW_PRODUCTS = 1, NEW_SALE, SEARCH_PRODUCT, SORT_PRODUCTS,
    RESTOCK, ADD_PRODUCTS, SALES_REPORT, RECEIPT_HISTORY, SAVE_EXIT
} MenuOption;

typedef enum {
    SNACKS, DRINKS, CANNED, TOILETRIES, NOODLES, CONDIMENTS, BREAD, HOUSEHOLD
} Category;
typedef enum { PAY_CASH = 1, PAY_GCASH, PAY_PAYMAYA } PayMethod;

typedef struct {
    int      id;
    char     name[30];
    Category category;
    int      price;
    int      stock;
    int      sold;
} Product;

typedef struct {
    char method[20];
    char mobile[30];
    long refNo;
    int  ewallet;
    int  cash;
    int  change;
} Payment;

const char categoryNames[CAT_COUNT][20] = {"Snacks", "Drinks", "Canned", "Toiletries",
                                           "Noodles", "Condiments", "Bread", "Household"
                                          };
const char payNames[PAY_COUNT][10]      = {"Cash", "GCash", "PayMaya"};


static const Product defaults[] = {
    {1,  "Piattos",               SNACKS,      25,  30,   0},
    {2,  "Nova",                  SNACKS,      25,  25,   0},
    {3,  "Skyflakes",             SNACKS,       9,  40,   0},
    {4,  "Oishi Prawn Crackers",  SNACKS,      10,  20,   0},
    {5,  "Chippy",                SNACKS,      15,  22,   0},
    {6,  "Clover Chips",          SNACKS,      12,  25,   0},
    {7,  "Cheezy",                SNACKS,      12,  20,   0},
    {8,  "Boy Bawang",            SNACKS,      12,  18,   0},
    {9,  "Rebisco Crackers",      SNACKS,       8,  35,   0},
    {10, "Hansel Mocha",          SNACKS,       8,  30,   0},
    {11, "Coca-Cola 1.5L",        DRINKS,      80,  15,   0},
    {12, "Royal 1.5L",            DRINKS,      75,  10,   0},
    {13, "Sprite 1.5L",           DRINKS,      75,  12,   0},
    {14, "Mountain Dew 1.5L",     DRINKS,      75,  10,   0},
    {15, "C2 Apple",              DRINKS,      20,  24,   0},
    {16, "Water 500mL",           DRINKS,      20,  30,   0},
    {17, "Zesto Orange",          DRINKS,      10,  36,   0},
    {18, "Kopiko 3in1",           DRINKS,      12,  50,   0},
    {19, "Nescafe Classic Stick", DRINKS,       6,  60,   0},
    {20, "Milo Sachet",           DRINKS,      12,  40,   0},
    {21, "Century Tuna",          CANNED,      38,  20,   0},
    {22, "Argentina Corned Beef", CANNED,      45,   4,   0},
    {23, "Purefoods Corned Beef", CANNED,      52,  10,   0},
    {24, "555 Sardines",          CANNED,      25,  30,   0},
    {25, "Ligo Sardines",         CANNED,      28,  18,   0},
    {26, "Mega Sardines",         CANNED,      24,  25,   0},
    {27, "Ma Ling Luncheon Meat", CANNED,      95,   8,   0},
    {28, "CDO Meat Loaf",         CANNED,      30,  15,   0},
    {29, "Safeguard Soap",        TOILETRIES,  40,  12,   0},
    {30, "Colgate 50mL",          TOILETRIES,  55,   3,   0},
    {31, "Close-Up 50mL",         TOILETRIES,  60,   8,   0},
    {32, "Palmolive Sachet",      TOILETRIES,   8,  60,   0},
    {33, "Creamsilk Sachet",      TOILETRIES,   8,  50,   0},
    {34, "H&S Shampoo Sachet",    TOILETRIES,   8,  40,   0},
    {35, "Tissue Roll",           TOILETRIES,  20,  15,   0},
    {36, "Lucky Me Pancit Canton",NOODLES,     18,  40,   0},
    {37, "Lucky Me Beef Mami",    NOODLES,     14,  35,   0},
    {38, "Lucky Me Sotanghon",    NOODLES,     14,  20,   0},
    {39, "Payless Xtra Big",      NOODLES,     16,  25,   0},
    {40, "Quickchow Mami",        NOODLES,     13,  20,   0},
    {41, "Nissin Cup Noodles",    NOODLES,     30,  18,   0},
    {42, "Datu Puti Vinegar",     CONDIMENTS,  22,  12,   0},
    {43, "Silver Swan Soy Sauce", CONDIMENTS,  25,  10,   0},
    {44, "UFC Banana Ketchup",    CONDIMENTS,  35,   8,   0},
    {45, "Mama Sita Oyster Sauce",CONDIMENTS,  40,   6,   0},
    {46, "Del Monte Spag Sauce",  CONDIMENTS,  55,   8,   0},
    {47, "Magic Sarap",           CONDIMENTS,   5,  80,   0},
    {48, "Knorr Cubes",           CONDIMENTS,   7,  50,   0},
    {49, "Iodized Salt",          CONDIMENTS,  15,  20,   0},
    {50, "Gardenia Classic",      BREAD,       85,   6,   0},
    {51, "Pandesal (10 pcs)",     BREAD,       30,  10,   0},
    {52, "Spanish Bread",         BREAD,       10,  20,   0},
    {53, "Joy Dishwashing",       HOUSEHOLD,   25,  15,   0},
    {54, "Surf Powder Sachet",    HOUSEHOLD,   12,  40,   0},
    {55, "Downy Sachet",          HOUSEHOLD,   10,  40,   0},
    {56, "Zonrox Bleach",         HOUSEHOLD,   30,  10,   0},
    {57, "Posporo (Matches)",     HOUSEHOLD,    3,  50,   0}
};

// Input helpers
void     readLine(const char *prompt, char *buf, int size);
int      readInt(const char *prompt, int *out);

// IFile inventory
Product *loadDefaults(int *count);
Product *loadInventory(int *count);
int      saveInventory(const Product inv[], int count);

// for Product display and search for product
void     showProducts(const Product inv[], int count);
Product *findById(Product inv[], int count, int id);
void     toLowerCopy(const char *src, char *dest, int size);
void     searchProducts(const Product inv[], int count);

// Sorting
int      byName(const Product *a, const Product *b);
int      byPrice(const Product *a, const Product *b);
int      byStock(const Product *a, const Product *b);
int      byBestSeller(const Product *a, const Product *b);
void     sortProducts(Product inv[], int count, int (*compare)(const Product *, const Product *));
void     sortMenu(Product inv[], int count);

// Stock management
void     restockProduct(Product inv[], int count);
void     addProducts(Product **inv, int *count);

// Sale and payment
void     newSale(Product inv[], int count, int summary[][PAY_COUNT]);
int      cartTotal(const Product inv[], const int cart[], int count);
int      askPayment(int total, Payment *pay);
int      processEwallet(const char *method, int total, Payment *pay);
int      isValidMobile(const char *num);

// Receipts and reports
void     printReceipt(FILE *out, const Product inv[], const int cart[],
                      int count, int total, const Payment *pay);
void     saveReceipt(const Product inv[], const int cart[],
                     int count, int total, const Payment *pay);
void     salesReport(const Product inv[], int count, int summary[][PAY_COUNT]);
void     viewHistory(void);

// Visual effects
void     delay(int seconds);
void     loading(const char *text);

int main() {
    int option;
    int running = 1;
    int count = 0;
    int salesSummary[CAT_COUNT][PAY_COUNT] = {{0}};
    Product *inventory;

    srand((unsigned)time(NULL));

    inventory = loadInventory(&count);
    if (inventory == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    while (running) {
        printf("\t __________________________________\n");
        printf("\t|         " BOLD "==> %s <==" RESET "       |\n", STORE_NAME);
        printf("\t|__________________________________|\n");
        printf("\t|   %-31s|\n", "1. View Products");
        printf("\t|   %-31s|\n", "2. New Sale");
        printf("\t|   %-31s|\n", "3. Search Product");
        printf("\t|   %-31s|\n", "4. Sort Products");
        printf("\t|   %-31s|\n", "5. Restock Product");
        printf("\t|   %-31s|\n", "6. Add New Products");
        printf("\t|   %-31s|\n", "7. Sales Report");
        printf("\t|   %-31s|\n", "8. Receipt History");
        printf("\t|   %-31s|\n", "9. Save & Exit");
        printf("\t|__________________________________|\n");

        if (!readInt("\t  Choose (1-9): ", &option)) {
            printf("Enter a number only.\n");
            continue;
        }

        switch ((MenuOption)option) {
        case VIEW_PRODUCTS:
            showProducts(inventory, count);
            break;
        case NEW_SALE:
            newSale(inventory, count, salesSummary);
            break;
        case SEARCH_PRODUCT:
            searchProducts(inventory, count);
            break;
        case SORT_PRODUCTS:
            sortMenu(inventory, count);
            break;
        case RESTOCK:
            restockProduct(inventory, count);
            break;
        case ADD_PRODUCTS:
            addProducts(&inventory, &count);
            break;
        case SALES_REPORT:
            salesReport(inventory, count, salesSummary);
            break;
        case RECEIPT_HISTORY:
            viewHistory();
            break;
        case SAVE_EXIT:
            saveInventory(inventory, count);
            printf("\n\tThank you! Goodbye.\n");
            running = 0;
            break;
        default:
            printf("Invalid choice!\n");
        }
    }

    free(inventory);
    return 0;
}


// Input helpers

void readLine(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        printf("\nInput closed. Goodbye!\n");
        exit(0);
    }
    buf[strcspn(buf, "\n")] = '\0';
}

int readInt(const char *prompt, int *out) {
    char buf[64];
    char *end;
    long value;

    readLine(prompt, buf, sizeof(buf));
    value = strtol(buf, &end, 10);

    if (end == buf || *end != '\0') {
        return 0;
    }
    *out = (int)value;
    return 1;
}


// Inventory file

Product *loadDefaults(int *count) {
    Product *inv = (Product *)malloc(DEFAULT_COUNT * sizeof(Product));

    if (inv != NULL) {
        memcpy(inv, defaults, sizeof(defaults));
        *count = DEFAULT_COUNT;
    }
    return inv;
}

Product *loadInventory(int *count) {
    FILE *fp = fopen(INVENTORY_FILE, "r");
    Product *inv;
    int cat;

    if (fp == NULL) {
        return loadDefaults(count);
    }

    if (fscanf(fp, "%d", count) != 1 || *count <= 0) {
        fclose(fp);
        printf("%s is empty or damaged. Loading default products.\n", INVENTORY_FILE);
        return loadDefaults(count);
    }

    inv = (Product *)malloc(*count * sizeof(Product));
    if (inv == NULL) {
        fclose(fp);
        return NULL;
    }

    for (int i = 0; i < *count; i++) {
        if (fscanf(fp, " %d|%29[^|]|%d|%d|%d|%d", &inv[i].id, inv[i].name, &cat,
                   &inv[i].price, &inv[i].stock, &inv[i].sold) != 6) {
            *count = i;
            break;
        }
        inv[i].category = (Category)cat;
    }
    fclose(fp);
    return inv;
}

int saveInventory(const Product inv[], int count) {
    FILE *fp = fopen(INVENTORY_FILE, "w");

    if (fp == NULL) {
        printf("Warning: could not save %s\n", INVENTORY_FILE);
        return 0;
    }

    fprintf(fp, "%d\n", count);
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%d|%d|%d|%d\n", inv[i].id, inv[i].name, inv[i].category,
                inv[i].price, inv[i].stock, inv[i].sold);
    }
    fclose(fp);
    return 1;
}


//Product display

void showProducts(const Product inv[], int count) {
    printf("\n _____________________________________________________________\n");
    printf("| %-4s %-22s %-11s %-6s %-6s %-5s |\n", "ID", "Name", "Category", "Price", "Stock", "Note");
    printf("|_____________________________________________________________|\n");

    for (int i = 0; i < count; i++) {
        const char *note = "";

        if (inv[i].stock == 0) {
            note = "OUT";
        } else if (inv[i].stock <= LOW_STOCK) {
            note = "LOW";
        }

        printf("| %-4d %-22s %-11s %-6d %-6d %-5s |\n", inv[i].id, inv[i].name,
               categoryNames[inv[i].category], inv[i].price, inv[i].stock, note);
    }
    printf("|_____________________________________________________________|\n");
}

Product *findById(Product inv[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (inv[i].id == id) {
            return &inv[i];
        }
    }
    return NULL;
}

void toLowerCopy(const char *src, char *dest, int size) {
    int i = 0;

    while (src[i] != '\0' && i < size - 1) {
        dest[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}

void searchProducts(const Product inv[], int count) {
    char keyword[30], key[30], name[30];
    int found = 0;

    readLine("\nEnter product name to search: ", keyword, sizeof(keyword));
    if (strlen(keyword) == 0) {
        printf("Search cannot be empty.\n");
        return;
    }
    toLowerCopy(keyword, key, sizeof(key));

    printf("\nResults for \"%s\":\n", keyword);
    for (int i = 0; i < count; i++) {
        toLowerCopy(inv[i].name, name, sizeof(name));
        if (strstr(name, key) != NULL) {
            printf("  [%d] %-22s P%-5d Stock: %d\n", inv[i].id, inv[i].name,
                   inv[i].price, inv[i].stock);
            found++;
        }
    }

    if (found == 0) {
        printf("  No product found.\n");
    }
}


// Sorting

int byName(const Product *a, const Product *b) {
    return strcmp(a->name, b->name);
}

int byPrice(const Product *a, const Product *b) {
    return a->price - b->price;
}

int byStock(const Product *a, const Product *b) {
    return a->stock - b->stock;
}

int byBestSeller(const Product *a, const Product *b) {
    return b->sold - a->sold;
}

void sortProducts(Product inv[], int count,
                  int (*compare)(const Product *, const Product *)) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (compare(&inv[j], &inv[j + 1]) > 0) {
                Product temp = inv[j];
                inv[j] = inv[j + 1];
                inv[j + 1] = temp;
            }
        }
    }
}

void sortMenu(Product inv[], int count) {
    int choice;
    int (*compare)(const Product *, const Product *) = NULL;

    printf("\nSort by:\n  1. Name (A-Z)\n  2. Price (low to high)\n");
    printf("  3. Stock (low to high)\n  4. Best seller\n");
    if (!readInt("Choose (1-4): ", &choice)) {
        printf("Enter a number only.\n");
        return;
    }

    switch (choice) {
    case 1:
        compare = byName;
        break;
    case 2:
        compare = byPrice;
        break;
    case 3:
        compare = byStock;
        break;
    case 4:
        compare = byBestSeller;
        break;
    default:
        printf("Invalid choice!\n");
        return;
    }

    sortProducts(inv, count, compare);
    showProducts(inv, count);
}


// Stock management

void restockProduct(Product inv[], int count) {
    int id, qty;
    Product *p;

    showProducts(inv, count);
    if (!readInt("\nEnter product ID to restock: ", &id)) {
        printf("Enter a number only.\n");
        return;
    }

    p = findById(inv, count, id);
    if (p == NULL) {
        printf("Product not found!\n");
        return;
    }

    if (!readInt("Quantity to add: ", &qty) || qty <= 0) {
        printf("Invalid quantity!\n");
        return;
    }

    p->stock += qty;
    printf("%s now has %d in stock.\n", p->name, p->stock);
    saveInventory(inv, count);
}

void addProducts(Product **inv, int *count) {
    int n, cat, nextId = 0;
    char catPrompt[30];
    Product *temp;

    if (!readInt("\nHow many new products to add? (1-10): ", &n) || n < 1 || n > 10) {
        printf("Enter 1 to 10 only.\n");
        return;
    }

    temp = (Product *)realloc(*inv, (*count + n) * sizeof(Product));
    if (temp == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    *inv = temp;

    for (int i = 0; i < *count; i++) {
        if ((*inv)[i].id > nextId) {
            nextId = (*inv)[i].id;
        }
    }

    for (int k = 0; k < n; k++) {
        Product *p = *inv + *count;

        printf("\n-- Product %d of %d --\n", k + 1, n);
        do {
            readLine("Name: ", p->name, sizeof(p->name));
            if (strlen(p->name) == 0) {
                printf("Name cannot be empty.\n");
            }
        } while (strlen(p->name) == 0);

        for (int c = 0; p->name[c] != '\0'; c++) {
            if (p->name[c] == '|') {
                p->name[c] = '-';
            }
        }

        for (int c = 0; c < CAT_COUNT; c++) {
            printf("  %d. %s\n", c + 1, categoryNames[c]);
        }
        snprintf(catPrompt, sizeof(catPrompt), "Category (1-%d): ", CAT_COUNT);
        while (!readInt(catPrompt, &cat) || cat < 1 || cat > CAT_COUNT) {
            printf("Invalid category!\n");
        }
        while (!readInt("Price: ", &p->price) || p->price <= 0) {
            printf("Price must be more than 0.\n");
        }
        while (!readInt("Starting stock: ", &p->stock) || p->stock < 0) {
            printf("Stock cannot be negative.\n");
        }

        p->id = ++nextId;
        p->category = (Category)(cat - 1);
        p->sold = 0;
        (*count)++;
        printf("Added %s (ID %d).\n", p->name, p->id);
    }

    saveInventory(*inv, *count);
}


// Sale and payment

void newSale(Product inv[], int count, int summary[][PAY_COUNT]) {
    int *cart = (int *)calloc(count, sizeof(int));
    int id, qty, total, method;
    Product *p;
    Payment pay;

    if (cart == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    showProducts(inv, count);

    while (1) {
        if (!readInt("\nEnter product ID (0 = checkout, -1 = show list): ", &id)) {
            printf("Enter a number only!\n");
            continue;
        }
        if (id == 0) {
            break;
        }
        if (id == -1) {
            showProducts(inv, count);
            continue;
        }

        p = findById(inv, count, id);
        if (p == NULL) {
            printf("Product not found!\n");
            continue;
        }

        int index = (int)(p - inv);

        if (p->stock == 0) {
            printf("Sorry, %s is out of stock.\n", p->name);
            continue;
        }

        if (!readInt("How many? : ", &qty) || qty <= 0) {
            printf("Invalid quantity!\n");
        } else if (cart[index] + qty > p->stock) {
            printf("Only %d %s left in stock.\n", p->stock - cart[index], p->name);
        } else {
            cart[index] += qty;
            printf("Added %d x %s to cart.\n", qty, p->name);
        }
    }

    total = cartTotal(inv, cart, count);
    if (total == 0) {
        printf("\nCart is empty. Sale cancelled.\n");
        free(cart);
        return;
    }

    method = askPayment(total, &pay);

    for (int i = 0; i < count; i++) {
        if (cart[i] > 0) {
            inv[i].stock -= cart[i];
            inv[i].sold  += cart[i];
            summary[inv[i].category][method - 1] += inv[i].price * cart[i];
        }
    }

    printReceipt(stdout, inv, cart, count, total, &pay);
    saveReceipt(inv, cart, count, total, &pay);
    saveInventory(inv, count);

    free(cart);
}

int cartTotal(const Product inv[], const int cart[], int count) {
    int total = 0;

    for (int i = 0; i < count; i++) {
        total += inv[i].price * cart[i];
    }
    return total;
}

int askPayment(int total, Payment *pay) {
    int choice;

    while (1) {
        printf("\nTotal to pay: P%d\n", total);
        printf("\n##" BOLD "PAYMENT METHOD" RESET "##\n");
        printf("1. Cash\n2. GCash\n3. PayMaya\n");

        if (!readInt("\nChoose (1-3): ", &choice)) {
            printf("Please enter a number only!\n");
            continue;
        }

        pay->ewallet = 0;
        pay->refNo = 0;
        pay->cash = 0;
        pay->change = 0;
        pay->mobile[0] = '\0';

        switch ((PayMethod)choice) {
        case PAY_CASH:
            strcpy(pay->method, "Cash");
            while (!readInt("Cash received: ", &pay->cash) || pay->cash < total) {
                printf("Not enough cash! Total is P%d.\n", total);
            }
            pay->change = pay->cash - total;
            return PAY_CASH;
        case PAY_GCASH:
        case PAY_PAYMAYA:
            if (processEwallet(payNames[choice - 1], total, pay)) {
                return choice;
            }
            printf("Payment failed. Please choose again.\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    }
}

int processEwallet(const char *method, int total, Payment *pay) {
    int otp, input;

    strcpy(pay->method, method);

    while (1) {
        readLine("Enter mobile number (09XXXXXXXXX): ", pay->mobile, sizeof(pay->mobile));
        if (isValidMobile(pay->mobile)) {
            break;
        }
        printf("Invalid number! Must be 11 digits and start with 09.\n");
    }

    loading("Sending OTP");
    otp = 100000 + rand() % 900000;
    printf("Your %s OTP is: %d\n", method, otp);

    for (int tries = 1; tries <= OTP_ATTEMPTS; tries++) {
        if (readInt("Enter OTP: ", &input) && input == otp) {
            loading("Processing payment");
            pay->ewallet = total;
            pay->refNo = 1000000000L + rand() % 900000000;
            printf("Payment of P%d via %s successful!\n", total, method);
            return 1;
        }
        printf("Wrong OTP! %d attempt(s) left.\n", OTP_ATTEMPTS - tries);
    }
    return 0;
}

int isValidMobile(const char *num) {
    if (strlen(num) != 11 || num[0] != '0' || num[1] != '9') {
        return 0;
    }
    for (int i = 0; num[i] != '\0'; i++) {
        if (!isdigit((unsigned char)num[i])) {
            return 0;
        }
    }
    return 1;
}


// Receipts and reports

void printReceipt(FILE *out, const Product inv[], const int cart[],
                  int count, int total, const Payment *pay) {
    char date[40];
    time_t now = time(NULL);

    strftime(date, sizeof(date), "%Y-%m-%d %H:%M:%S", localtime(&now));

    fprintf(out, "\n========================================\n");
    fprintf(out, "        %s\n", STORE_NAME);
    fprintf(out, "        %s\n", date);
    fprintf(out, "========================================\n");
    for (int i = 0; i < count; i++) {
        if (cart[i] > 0) {
            fprintf(out, "%-22s x%-3d P%d\n", inv[i].name, cart[i],
                    inv[i].price * cart[i]);
        }
    }
    fprintf(out, "----------------------------------------\n");
    fprintf(out, "TOTAL: P%d\n", total);
    fprintf(out, "Paid via: %s\n", pay->method);

    if (pay->ewallet > 0) {
        fprintf(out, "Mobile: %s\n", pay->mobile);
        fprintf(out, "Ref No: %ld\n", pay->refNo);
    } else {
        fprintf(out, "Cash: P%d\n", pay->cash);
        fprintf(out, "Change: P%d\n", pay->change);
    }
    fprintf(out, "========================================\n");
    fprintf(out, "      Thank you for shopping!\n\n");
}

void saveReceipt(const Product inv[], const int cart[],
                 int count, int total, const Payment *pay) {
    FILE *fp = fopen(RECEIPT_FILE, "a");

    if (fp == NULL) {
        printf("Warning: could not save receipt.\n");
        return;
    }
    printReceipt(fp, inv, cart, count, total, pay);
    fclose(fp);
}

void salesReport(const Product inv[], int count, int summary[][PAY_COUNT]) {
    int grand = 0, best = -1;

    printf("\n%-12s %-8s %-8s %-8s %-8s\n", "Category", "Cash", "GCash", "PayMaya", "Total");
    for (int c = 0; c < CAT_COUNT; c++) {
        int rowTotal = 0;

        printf("%-12s", categoryNames[c]);
        for (int m = 0; m < PAY_COUNT; m++) {
            printf(" %-8d", summary[c][m]);
            rowTotal += summary[c][m];
        }
        printf(" %-8d\n", rowTotal);
        grand += rowTotal;
    }
    printf("\nGrand total sales (this session): P%d\n", grand);

    for (int i = 0; i < count; i++) {
        if (inv[i].sold > 0 && (best == -1 || inv[i].sold > inv[best].sold)) {
            best = i;
        }
    }
    if (best != -1) {
        printf("Best seller: %s (%d sold)\n", inv[best].name, inv[best].sold);
    }
}

void viewHistory(void) {
    FILE *fp = fopen(RECEIPT_FILE, "r");
    int ch;

    if (fp == NULL) {
        printf("\nNo receipts yet.\n");
        return;
    }
    while ((ch = fgetc(fp)) != EOF) {
        putchar(ch);
    }
    fclose(fp);
}


// delay time

void delay(int seconds) {
    time_t start = time(NULL);

    while (time(NULL) - start < seconds) {

    }
}

void loading(const char *text) {
    printf("%s", text);
    fflush(stdout);
    for (int i = 0; i < 3; i++) {
        delay(1);
        printf(".");
        fflush(stdout);
    }
    printf("\n");
}


