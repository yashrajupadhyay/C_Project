#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define max_seats 100
#define admin_pass "admin123"

struct Flight
{
    int id;
    char name[30], to[30], from[30];
    float price;
    int total_seats;
    int seats[max_seats];
};

struct Passenger
{
    int pid;
    char name[30];
    int flight_id;
    int seat_no;
};

int adminLogin()
{
    char password[20];
    printf("Enter password: ");
    scanf("%s", password);
    return strcmp(password, admin_pass) == 0;
}

void addFlight()
{
    struct Flight f;
    FILE *fp = fopen("Flight_details.txt", "a");
    if (!fp)
    {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter flight id: ");
    scanf("%d", &f.id);

    printf("Enter flight name: ");
    scanf("%s", f.name);

    printf("From: ");
    scanf("%s", f.from);

    printf("To: ");
    scanf("%s", f.to);

    printf("Enter price: ");
    scanf("%f", &f.price);

    printf("Enter total seats (max %d): ", max_seats);
    scanf("%d", &f.total_seats);

    if (f.total_seats > max_seats)
        f.total_seats = max_seats;

    fprintf(fp, "%d,%s,%s,%s,%.2f,%d\n", f.id, f.name, f.from, f.to, f.price, f.total_seats);

    fclose(fp);
    printf("Flight added successfully.\n");
}

void showSeats(struct Flight f)
{
    int seats[max_seats] = {0};
    FILE *bp = fopen("bookings.txt", "r");
    if (bp)
    {
        struct Passenger ptemp;
        while (fscanf(bp, "%d %d %29s %d", &ptemp.pid, &ptemp.flight_id, ptemp.name, &ptemp.seat_no) != EOF)
        {
            if (ptemp.flight_id == f.id && ptemp.seat_no >= 1 && ptemp.seat_no <= f.total_seats)
                seats[ptemp.seat_no - 1] = 1; // mark booked
        }
        fclose(bp);
    }
    int freeseat = 0;
    printf("available Seats : \n");
    for (int i = 0; i < f.total_seats; i++)
    {
        if (f.seats[i] == 0)
        {
            printf("%d[O] ", i + 1);
            freeseat++;
        }
        else
        {
            printf("%d[X] ", i + 1);
        }
        if ((i + 1) % 10 == 0)
            printf("\n");
    }
    printf("\nTotal free seats: %d/%d\n", freeseat, f.total_seats);
}
void showFlights()
{
    FILE *fp = fopen("Flight_details.txt", "r");
    if (!fp)
    {
        printf("Error opening file!\n");
        return;
    }

    struct Flight f;
    while (fscanf(fp, "%d,%29[^,],%29[^,],%29[^,],%f,%d",
                  &f.id, f.name, f.from, f.to, &f.price, &f.total_seats) != EOF)
    {
        printf("\nFlight %d: %s (%s -> %s) | Total Seats: %d | Price: %.2f\n",
               f.id, f.name, f.from, f.to, f.total_seats, f.price);

        // Call showSeats without reading seats from file
        showSeats(f);
    }

    fclose(fp);
}

void showBookings()
{
    FILE *bp = fopen("bookings.txt", "r");
    if (!bp)
    {
        printf("No bookings found!\n");
        return;
    }

    struct Passenger p;
    int count = 0;

    printf("\n--- All Bookings ---\n");

    while (1)
    {
        int read = fscanf(bp, "%d %d %29s %d", &p.pid, &p.flight_id, p.name, &p.seat_no);

        if (read == EOF)
            break;

        if (read != 4)
        {
            char temp[100];
            fgets(temp, sizeof(temp), bp);
            continue;
        }

        printf("Booking ID: %d | Flight: %d | Passenger: %s | Seat: %d\n", p.pid, p.flight_id, p.name, p.seat_no);
        count++;
    }

    if (count == 0)
        printf("No valid bookings found.\n");

    fclose(bp);
}

void generateBill(struct Passenger p, struct Flight f)
{
    printf("\n--- BILL ---\n");
    printf("Booking ID : %d\n", p.pid);
    printf("Passenger  : %s\n", p.name);
    printf("Flight     : %s\n", f.name);
    printf("Route      : %s -> %s\n", f.from, f.to);
    printf("Seat No.   : %d\n", p.seat_no);
    printf("Amount     : ₹%.2f\n", f.price);

    FILE *bill = fopen("bill.txt", "a");
    if (!bill)
    {
        printf("Error: Unable to open bill file!\n");
        return;
    }

    fprintf(bill, "BookingID: %d | Passenger: %s | Flight: %s | Route: %s->%s | Seat: %d | Amount: %.2f\n", p.pid, p.name, f.name, f.from, f.to, p.seat_no, f.price);
    fclose(bill);

    printf("\nBill saved successfully \n");
}

void bookTicket()
{
    int flight_id, seat, found = 0;
    struct Flight f;
    struct Passenger p;
    printf("Enter flight id: ");
    scanf("%d", &flight_id);

    FILE *fp = fopen("Flight_details.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!fp || !temp)
    {
        printf("Error opening file!\n");
        return;
    }

    while (fscanf(fp, "%d,%29[^,],%29[^,],%29[^,],%f,%d", &f.id, f.name, f.from, f.to, &f.price, &f.total_seats) != EOF)
    {
        for (int i = 0; i < f.total_seats; i++)
        {
            fscanf(fp, ",%d", &f.seats[i]);
        }
        if (flight_id == f.id)
        {
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found)
    {
        printf("Flight not found.\n");
        return;
    }
    int seats[max_seats] = {0};
    FILE *bp = fopen("bookings.txt", "r");
    if (bp)
    {
        struct Passenger ptemp;
        while (fscanf(bp, "%d %d %29s %d", &ptemp.pid, &ptemp.flight_id, ptemp.name, &ptemp.seat_no) != EOF)
        {
            if (ptemp.flight_id == flight_id && ptemp.seat_no >= 1 && ptemp.seat_no <= f.total_seats)
                seats[ptemp.seat_no - 1] = 1; // marked as booked
        }
        fclose(bp);
    }
    int freeseat = 0;
    printf("Available Seats : \n");
    for (int i = 0; i < f.total_seats; i++)
    {
        if (seats[i] == 0)
        {
            printf("%d[O] ", i + 1);
            freeseat++;
        }
        else
        {
            printf("%d[X] ", i + 1);
        }
        if ((i + 1) % 10 == 0)
            printf("\n");
    }
    printf("\nTotal free seats: %d/%d\n", freeseat, f.total_seats);

    if (freeseat == 0)
    {
        printf("No seats available!\n");
        return;
    }
    printf("Enter seat number to book: ");
    scanf("%d", &seat);
    if (seat < 1 || seat > f.total_seats || seats[seat - 1] == 1)
    {
        printf("Invalid or already booked seat!\n");
        return;
    }
    struct Passenger newP;
    FILE *b = fopen("bookings.txt", "a");

    if (!b)
    {
        printf("Error opening bookings file!\n");
        return;
    }
    newP.pid = (int)time(NULL) % 100000;

    newP.flight_id = f.id;
    newP.seat_no = seat;

    printf("Enter passenger name: ");
    scanf(" %29[^\n]", newP.name);

    fprintf(b, "%d %d %s %d\n", newP.pid, newP.flight_id, newP.name, newP.seat_no);
    fclose(b);

    generateBill(newP, f);
    printf("Ticket booked successfully! Your Booking ID: %d\n", newP.pid);
}

void deleteFlight()
{
    int flight_id, found = 0;
    struct Flight f;

    printf("Enter Flight ID to delete: ");
    scanf("%d", &flight_id);

    FILE *fp = fopen("Flight_details.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (!fp || !temp)
    {
        printf("Error opening file!\n");
        return;
    }

    while (fscanf(fp, "%d,%29[^,],%29[^,],%29[^,],%f,%d",
                  &f.id, f.name, f.from, f.to, &f.price, &f.total_seats) != EOF)
    {
        if (f.id != flight_id)
        {
            fprintf(temp, "%d,%s,%s,%s,%.2f,%d\n",
                    f.id, f.name, f.from, f.to, f.price, f.total_seats);
        }
        else
        {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("Flight_details.txt");
    rename("temp.txt", "Flight_details.txt");

    if (found)
        printf("Flight with ID %d deleted successfully!\n", flight_id);
    else
        printf("Flight ID not found!\n");
}

void cancelTicket()
{
    int booking_id, found = 0;
    struct Passenger p;

    printf("Enter Booking ID to cancel: ");
    scanf("%d", &booking_id);

    FILE *bp = fopen("bookings.txt", "r");
    FILE *temp = fopen("temp_bookings.txt", "w");

    if (!bp || !temp)
    {
        printf("Error opening file!\n");
        return;
    }

    while (fscanf(bp, "%d %d %29s %d", &p.pid, &p.flight_id, p.name, &p.seat_no) != EOF)
    {
        if (p.pid != booking_id)
        {
            fprintf(temp, "%d %d %s %d\n", p.pid, p.flight_id, p.name, p.seat_no);
        }
        else
        {
            found = 1;
        }
    }

    fclose(bp);
    fclose(temp);

    remove("bookings.txt");
    rename("temp_bookings.txt", "bookings.txt");

    if (found)
        printf("Booking with ID %d cancelled successfully!\n", booking_id);
    else
        printf("Booking ID not found!\n");
}

int main()
{
    int choice;

    while (1)
    {
        printf(
            "1. Add Flights (Admin only).\n"
            "2. Delete Flights (Admin only).\n"
            "3. Show Flights.\n"
            "4. Book Ticket.\n"
            "5. Cancel Ticket.\n"
            "6. Show Bookings.\n"
            "7. Exit.\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            if (adminLogin())
                addFlight();
            else
                printf("Wrong Password!\n");
            break;

        case 2:
            if (adminLogin())
                deleteFlight();
            else
                printf("Wrong Password!\n");
            break;

        case 3:
            showFlights();
            break;

        case 4:
            bookTicket();
            break;

        case 5:
            cancelTicket();
            break;

        case 6:
            showBookings();
            break;

        case 7:
            printf("Thank you for using this flight booking system!\n");
            exit(0);

        default:
            printf("Invalid choice!\n");
        }
    }
    return 0;
}
