#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BOOKS 500
#define MAX_MEMBERS 200
#define TITLE_LEN 100
#define AUTHOR_LEN 60
#define NAME_LEN 60
#define BOOK_FILE "books.dat"
#define MEMBER_FILE "members.dat"

typedef struct {
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int total_copies;
    int available_copies;
} Book;

typedef struct {
    int id;
    char name[NAME_LEN];
    char phone[15];
    int borrowed_book_id; // 0 if none
} Member;

Book books[MAX_BOOKS];
Member members[MAX_MEMBERS];
int book_count = 0;
int member_count = 0;

/* --- Utility Functions --- */

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void read_line(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

void to_lowercase(const char *src, char *dest) {
    int i = 0;
    while (src[i]) {
        dest[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}


void load_data(void) {
    FILE *fp = fopen(BOOK_FILE, "rb");
    if (fp != NULL) {
        fread(&book_count, sizeof(int), 1, fp);
        if (book_count > MAX_BOOKS) book_count = MAX_BOOKS;
        fread(books, sizeof(Book), book_count, fp);
        fclose(fp);
    }

    fp = fopen(MEMBER_FILE, "rb");
    if (fp != NULL) {
        fread(&member_count, sizeof(int), 1, fp);
        if (member_count > MAX_MEMBERS) member_count = MAX_MEMBERS;
        fread(members, sizeof(Member), member_count, fp);
        fclose(fp);
    }
}

void save_data(void) {
    FILE *fp = fopen(BOOK_FILE, "wb");
    if (fp != NULL) {
        fwrite(&book_count, sizeof(int), 1, fp);
        fwrite(books, sizeof(Book), book_count, fp);
        fclose(fp);
    } else {
        printf("Error: Could not save book records.\n");
    }

    fp = fopen(MEMBER_FILE, "wb");
    if (fp != NULL) {
        fwrite(&member_count, sizeof(int), 1, fp);
        fwrite(members, sizeof(Member), member_count, fp);
        fclose(fp);
    } else {
        printf("Error: Could not save member records.\n");
    }
}

int find_book_index(int id) {
    for (int i = 0; i < book_count; i++) {
        if (books[i].id == id) return i;
    }
    return -1;
}

int find_member_index(int id) {
    for (int i = 0; i < member_count; i++) {
        if (members[i].id == id) return i;
    }
    return -1;
}

/* --- Book Operations --- */

void add_book(void) {
    if (book_count >= MAX_BOOKS) {
        printf("Error: Library capacity reached.\n");
        return;
    }

    Book b;
    printf("\nEnter Book ID: ");
    if (scanf("%d", &b.id) != 1) {
        printf("Invalid ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (find_book_index(b.id) != -1) {
        printf("Error: A book with ID %d already exists.\n", b.id);
        return;
    }

    printf("Enter Title: ");
    read_line(b.title, TITLE_LEN);

    printf("Enter Author: ");
    read_line(b.author, AUTHOR_LEN);

    printf("Enter Total Copies: ");
    if (scanf("%d", &b.total_copies) != 1 || b.total_copies < 1) {
        printf("Invalid copy count.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    b.available_copies = b.total_copies;
    books[book_count++] = b;
    save_data();
    printf("Book added successfully!\n");
}

void list_books(void) {
    if (book_count == 0) {
        printf("\nNo books in the library.\n");
        return;
    }

    printf("\n%-6s | %-30s | %-20s | %-5s | %-5s\n", "ID", "Title", "Author", "Total", "Avail");
    printf("-------------------------------------------------------------------------------\n");
    for (int i = 0; i < book_count; i++) {
        printf("%-6d | %-30.30s | %-20.20s | %-5d | %-5d\n",
               books[i].id, books[i].title, books[i].author,
               books[i].total_copies, books[i].available_copies);
    }
}

void search_books(void) {
    char query[TITLE_LEN];
    char lower_query[TITLE_LEN];
    char lower_title[TITLE_LEN];
    char lower_author[AUTHOR_LEN];
    int found = 0;

    printf("\nEnter title or author keyword to search: ");
    read_line(query, TITLE_LEN);
    to_lowercase(query, lower_query);

    printf("\nSearch Results:\n");
    for (int i = 0; i < book_count; i++) {
        to_lowercase(books[i].title, lower_title);
        to_lowercase(books[i].author, lower_author);
        if (strstr(lower_title, lower_query) != NULL || strstr(lower_author, lower_query) != NULL) {
            printf("ID: %d | %s by %s (Available: %d/%d)\n",
                   books[i].id, books[i].title, books[i].author,
                   books[i].available_copies, books[i].total_copies);
            found = 1;
        }
    }

    if (!found) {
        printf("No matching books found.\n");
    }
}

void delete_book(void) {
    int id;
    printf("\nEnter Book ID to delete: ");
    if (scanf("%d", &id) != 1) {
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    int idx = find_book_index(id);
    if (idx == -1) {
        printf("Book not found.\n");
        return;
    }

    if (books[idx].available_copies < books[idx].total_copies) {
        printf("Cannot delete book while copies are currently issued.\n");
        return;
    }

    for (int i = idx; i < book_count - 1; i++) {
        books[i] = books[i + 1];
    }
    book_count--;
    save_data();
    printf("Book deleted successfully.\n");
}


void register_member(void) {
    if (member_count >= MAX_MEMBERS) {
        printf("Error: Member capacity reached.\n");
        return;
    }

    Member m;
    printf("\nEnter Member ID: ");
    if (scanf("%d", &m.id) != 1) {
        printf("Invalid ID.\n");
        clear_input_buffer();
        return;
    }
    clear_input_buffer();

    if (find_member_index(m.id) != -1) {
        printf("Error: Member ID %d already exists.\n", m.id);
        return;
    }

    printf("Enter Member Name: ");
    read_line(m.name, NAME_LEN);

    printf("Enter Phone Number: ");
    read_line(m.phone, 15);

    m.borrowed_book_id = 0;
    members[member_count++] = m;
    save_data();
    printf("Member registered successfully!\n");
}

void list_members(void) {
    if (member_count == 0) {
        printf("\nNo members registered.\n");
        return;
    }

    printf("\n%-6s | %-25s | %-15s | %-12s\n", "ID", "Name", "Phone", "Borrowed ID");
    printf("------------------------------------------------------------------\n");
    for (int i = 0; i < member_count; i++) {
        printf("%-6d | %-25.25s | %-15s | %-12d\n",
               members[i].id, members[i].name, members[i].phone, members[i].borrowed_book_id);
    }
}


void issue_book(void) {
    int m_id, b_id;
    printf("\nEnter Member ID: ");
    if (scanf("%d", &m_id) != 1) { clear_input_buffer(); return; }
    printf("Enter Book ID: ");
    if (scanf("%d", &b_id) != 1) { clear_input_buffer(); return; }
    clear_input_buffer();

    int m_idx = find_member_index(m_id);
    int b_idx = find_book_index(b_id);

    if (m_idx == -1) {
        printf("Error: Member not found.\n");
        return;
    }
    if (b_idx == -1) {
        printf("Error: Book not found.\n");
        return;
    }
    if (members[m_idx].borrowed_book_id != 0) {
        printf("Error: Member already has a book issued (ID: %d).\n", members[m_idx].borrowed_book_id);
        return;
    }
    if (books[b_idx].available_copies <= 0) {
        printf("Error: No available copies of this book.\n");
        return;
    }

    members[m_idx].borrowed_book_id = b_id;
    books[b_idx].available_copies--;
    save_data();
    printf("Book '%s' issued to %s.\n", books[b_idx].title, members[m_idx].name);
}

void return_book(void) {
    int m_id;
    printf("\nEnter Member ID: ");
    if (scanf("%d", &m_id) != 1) { clear_input_buffer(); return; }
    clear_input_buffer();

    int m_idx = find_member_index(m_id);
    if (m_idx == -1) {
        printf("Error: Member not found.\n");
        return;
    }

    int b_id = members[m_idx].borrowed_book_id;
    if (b_id == 0) {
        printf("This member has no book currently issued.\n");
        return;
    }

    int b_idx = find_book_index(b_id);
    if (b_idx != -1) {
        books[b_idx].available_copies++;
    }
    members[m_idx].borrowed_book_id = 0;
    save_data();
    printf("Book ID %d returned successfully by %s.\n", b_id, members[m_idx].name);
}


int main(void) {
    int choice;
    load_data();

    while (1) {
        printf("\n=== LIBRARY MANAGEMENT SYSTEM ===\n");
        printf("1. Add Book\n");
        printf("2. List All Books\n");
        printf("3. Search Books\n");
        printf("4. Delete Book\n");
        printf("5. Register Member\n");
        printf("6. List All Members\n");
        printf("7. Issue Book\n");
        printf("8. Return Book\n");
        printf("9. Exit\n");
        printf("Select an option: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1: add_book(); break;
            case 2: list_books(); break;
            case 3: search_books(); break;
            case 4: delete_book(); break;
            case 5: register_member(); break;
            case 6: list_members(); break;
            case 7: issue_book(); break;
            case 8: return_book(); break;
            case 9:
                printf("Exiting. Data saved.\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}
