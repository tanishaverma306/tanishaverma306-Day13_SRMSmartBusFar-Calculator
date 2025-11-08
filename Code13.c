#include <stdio.h>

int main() {
    int n;
    printf("========= SRM Smart Bus Fare Calculator =========\n");
    printf("Enter number of passengers: ");
    if (scanf("%d", &n) != 1) return 0;
    getchar();

    char name[100];
    int age, travel_time;
    float distance;
    float totalRevenue = 0.0f;
    float highestFare = 0.0f;
    float lowestFare = 1e9f;

    for (int i = 1; i <= n; i++) {
        int applied_peak = 0, applied_child = 0, applied_senior = 0;
        float baseFare, fare;

        printf("--- Passenger %d ---\n", i);
        printf("Enter name: ");
        if (fgets(name, sizeof(name), stdin) == NULL) name[0] = '\0';
        int idx = 0;
        while (name[idx] != '\0' && name[idx] != '\n') idx++;
        if (name[idx] == '\n') name[idx] = '\0';

        printf("Enter age: ");
        if (scanf("%d", &age) != 1) age = 0;
        printf("Enter distance (in km): ");
        if (scanf("%f", &distance) != 1) distance = 0.0f;
        printf("Enter travel time (24-hour format): ");
        if (scanf("%d", &travel_time) != 1) travel_time = 0;
        getchar();

        baseFare = 10.0f * distance;
        fare = baseFare;

        if ((travel_time >= 8 && travel_time <= 10) || (travel_time >= 17 && travel_time <= 20)) {
            fare = fare * 1.20f;
            applied_peak = 1;
        }

        if (age < 12) {
            fare = fare * 0.50f;
            applied_child = 1;
        }

        if (age >= 60) {
            fare = fare * 0.70f;
            applied_senior = 1;
        }

        if (fare < 20.0f) fare = 20.0f;

        totalRevenue += fare;
        if (fare > highestFare) highestFare = fare;
        if (fare < lowestFare) lowestFare = fare;

        printf("Passenger: %s | Base Fare: ₹%f | ", name, baseFare);
        if (applied_child) {
            printf("Child Discount Applied | ");
        } else if (applied_senior) {
            printf("Senior Citizen Discount Applied | ");
        } else if (applied_peak) {
            printf("Peak Hour Surcharge Applied | ");
        } else {
            printf("No Discount/Surcharge | ");
        }
        printf("Final Fare:\n₹%f\n", fare);
    }

    printf("========= Daily Summary =========\n");
    printf("Total Passengers: %d\n", n);
    printf("Total Revenue Collected: ₹%f\n", totalRevenue);
    printf("Highest Fare: ₹%f\n", highestFare);
    printf("Lowest Fare: ₹%f\n", lowestFare);
    printf("=================================\n");

    return 0;
}


