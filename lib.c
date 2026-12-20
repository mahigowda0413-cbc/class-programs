#include <stdio.h>
#include <string.h>
#include "library.h"

void showMenu()
{
    printHeader("LIBRARY MANAGEMENT SYSTEM");

    printf("1. Add Book\n");
    printf("2. View All Books\n");
    printf("3. Search Books\n");
    printf("4. Update Book\n");
    printf("5. Delete Book\n");
    printf("6. Register Member\n");
    printf("7. View Members\n");
    printf("8. Search Members\n");
    printf("9. Update Member\n");
    printf("10. Delete Member\n");
    printf("11. Issue Book\n");
    printf("12. Return Book\n");
    printf("13. View Active Loans\n");
    printf("14. View Loan History\n");
    printf("15. Library Statistics\n");
    printf("16. Book Report\n");
    printf("17. Sort Books by Title\n");
    printf("18. Sort Books by Availability\n");
    printf("19. Export CSV\n");
    printf("0. Save and Exit\n");

    printLine();
}

int main()
{
    Book books[MAX_BOOKS];
    Member members[MAX_MEMBERS];
    Loan loans[MAX_LOANS];

    int bookCount = 0;
    int memberCount = 0;
    int loanCount = 0;
    int choice;

    loadLibrary(books, &bookCount,
                members, &memberCount,
                loans, &loanCount);

    printf("\nWelcome to Library Management System!\n");

    do
    {
        showMenu();

        choice = readInt("Enter your choice: ");

        switch(choice)
        {
            case 1:
                addBook(books, &bookCount);
                break;

            case 2:
                listBooks(books, bookCount);
                break;

            case 3:
                searchBooks(books, bookCount);
                break;

            case 4:
                updateBook(books, bookCount);
                break;

            case 5:
                deleteBook(books, &bookCount);
                break;

            case 6:
                addMember(members, &memberCount);
                break;

            case 7:
                listMembers(members, memberCount);
                break;

            case 8:
                searchMembers(members, memberCount);
                break;

            case 9:
                updateMember(members, memberCount);
                break;

            case 10:
                deleteMember(members, &memberCount);
                break;

            case 11:
                issueBook(books, bookCount,
                          members, memberCount,
                          loans, &loanCount);
                break;

            case 12:
                returnBook(books, bookCount,
                           loans, loanCount);
                break;

            case 13:
                listActiveLoans(loans, loanCount);
                break;

            case 14:
                listLoanHistory(loans, loanCount);
                break;

            case 15:
                showLibraryStatistics(
                    books, bookCount,
                    members, memberCount,
                    loans, loanCount);
                break;

            case 16:
                showBookReport(books, bookCount);
                break;

            case 17:
                sortBooksByTitle(books, bookCount);
                break;

            case 18:
                sortBooksByAvailableCopies(books, bookCount);
                break;

            case 19:
                exportLibraryCSV(
                    books, bookCount,
                    members, memberCount,
                    loans, loanCount);
                break;

            case 0:
                saveLibrary(
                    books, bookCount,
                    members, memberCount,
                    loans, loanCount);

                printf("Data saved successfully!\n");
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

        if(choice != 0)
        {
            pauseScreen();
        }

    } while(choice != 0);

    return 0;
}
