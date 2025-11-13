#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    char name[50];    // 书名
    char author[50];  // 作者
    float price;      // 价格
    int isBorrowed;   // 是否借出：0-未借出，1-已借出
} Book;

Book books[100];
int bookCount = 0;

// 函数声明
void showMainMenu();
void addBook();
void borrowBook();
void returnBook();
void queryBook();
void clearInputBuffer();
void waitForKey();  // 等待按键函数

int main(){
    int choice;
    while (1) {
        showMainMenu();
        printf("请选择操作 (1-4, 0-退出): ");
        if (scanf("%d", &choice) != 1) {
            printf("输入错误，请输入数字！\n");
            clearInputBuffer();
            waitForKey();  // 等待按键后再继续
            continue;
        }
        clearInputBuffer();
        
        switch(choice) {
            case 1:
                addBook();
                break;
            case 2:
                borrowBook();
                break;
            case 3:
                returnBook();
                break;
            case 4:
                queryBook();
                break;
            case 0:
                printf("感谢使用，再见！\n");
                return 0;
            default:
                printf("无效的选择，请重新输入！\n");
        }
        waitForKey();  // 统一等待按键返回主菜单
    }
}

// 清空输入缓冲区
void clearInputBuffer(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// 等待用户按任意键继续
void waitForKey() {
    printf("\n按任意键返回主菜单...");
    getchar();  //等待任意键（包括回车）
    printf("\n\n\n\n\n\n\n\n\n\n"); //清屏
}

// 显示主菜单
void showMainMenu() {
    printf("=====================\n");
    printf("     图书管理系统     \n");
    printf("=====================\n");
    printf("1. 图书入库\n");
    printf("2. 图书借阅\n");
    printf("3. 图书归还\n");
    printf("4. 图书查询\n");
    printf("0. 退出系统\n");
    printf("=====================\n");
}

// 图书入库
void addBook() {
    if (bookCount >= 100) {
        printf("图书馆已满，无法再入库图书！\n");
        return;
    }
    
    Book newBook;
    printf("\n----- 图书入库 -----\n");
    printf("请输入书名: ");
    fgets(newBook.name, 50, stdin);
    newBook.name[strcspn(newBook.name, "\n")] = '\0';
    
    printf("请输入作者: ");
    fgets(newBook.author, 50, stdin);
    newBook.author[strcspn(newBook.author, "\n")] = '\0';
    
    printf("请输入价格: ");
    while (scanf("%f", &newBook.price) != 1) {
        printf("价格输入错误，请重新输入: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    
    newBook.isBorrowed = 0;
    books[bookCount++] = newBook;
    printf("图书入库成功！\n");
}

// 图书借阅
void borrowBook() {
    if (bookCount == 0) {
        printf("图书馆暂无图书！\n");
        return;
    }
    
    printf("\n----- 图书借阅 -----\n");
    printf("可借阅的图书列表：\n");
    for (int i = 0; i < bookCount; i++) {
        printf("%d. 《%s》 - %s\n", i + 1, books[i].name, 
               books[i].isBorrowed ? "已借出" : "未借出");
    }
    
    int choice;
    printf("请选择要借阅的图书编号 (0-取消): ");
    while (scanf("%d", &choice) != 1) {
        printf("输入错误，请输入数字: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    
    if (choice == 0) {
        printf("已取消借阅操作\n");
        return;
    }
    
    if (choice < 1 || choice > bookCount) {
        printf("无效的图书编号！\n");
        return;
    }
    
    int index = choice - 1;
    if (books[index].isBorrowed) {
        printf("失败，此书已借出！\n");
    } else {
        books[index].isBorrowed = 1;
        printf("《%s》借阅成功！\n", books[index].name);
    }
}

// 图书归还
void returnBook() {
    if (bookCount == 0) {
        printf("图书馆暂无图书！\n");
        return;
    }
    
    int hasBorrowed = 0;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].isBorrowed) {
            hasBorrowed = 1;
            break;
        }
    }
    
    if (!hasBorrowed) {
        printf("当前没有已借出的图书！\n");
        return;
    }
    
    printf("\n----- 图书归还 -----\n");
    printf("已借出的图书列表：\n");
    for (int i = 0; i < bookCount; i++) {
        if (books[i].isBorrowed) {
            printf("%d. 《%s》\n", i + 1, books[i].name);
        }
    }
    
    int choice;
    printf("请选择要归还的图书编号 (0-取消): ");
    while (scanf("%d", &choice) != 1) {
        printf("输入错误，请输入数字: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    
    if (choice == 0) {
        printf("已取消归还操作\n");
        return;
    }
    
    if (choice < 1 || choice > bookCount) {
        printf("无效的图书编号！\n");
        return;
    }
    
    int index = choice - 1;
    if (!books[index].isBorrowed) {
        printf("错误，此书未借出！\n");
    } else {
        books[index].isBorrowed = 0;
        printf("《%s》归还成功！\n", books[index].name);
    }
}

// 图书查询
void queryBook() {
    if (bookCount == 0) {
        printf("图书馆暂无图书！\n");
        return;
    }
    
    printf("\n----- 图书查询 -----\n");
    printf("所有图书列表：\n");
    for (int i = 0; i < bookCount; i++) {
        printf("%d. 《%s》\n", i + 1, books[i].name);
    }
    
    int choice;
    printf("请选择要查询的图书编号 (0-取消): ");
    while (scanf("%d", &choice) != 1) {
        printf("输入错误，请输入数字: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    
    if (choice == 0) {
        printf("已取消查询操作\n");
        return;
    }
    
    if (choice < 1 || choice > bookCount) {
        printf("无效的图书编号！\n");
        return;
    }
    
    int index = choice - 1;
    int infoChoice;
    printf("\n查询《%s》的信息：\n", books[index].name);
    printf("1. 作者\n");
    printf("2. 价格\n");
    printf("3. 是否借出\n");
    printf("请选择查询内容: ");
    while (scanf("%d", &infoChoice) != 1) {
        printf("输入错误，请输入数字: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    
    switch (infoChoice) {
        case 1:
            printf("作者: %s\n", books[index].author);
            break;
        case 2:
            printf("价格: %.2f元\n", books[index].price);
            break;
        case 3:
            printf("是否借出: %s\n", books[index].isBorrowed ? "是" : "否");
            break;
        default:
            printf("无效的选择！\n");
    }
}