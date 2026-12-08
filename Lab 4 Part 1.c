#define _USE_MATH_DEFINES
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>

#define EARTH_RADIUS_KM 6371.0
#define MAX_WAYPOINTS 100

double distanceKm(double lat1, double lon1, double lat2, double lon2);
double getRouteLengthKm(const double lats[], const double lons[], int n);

int main(void)
{
	// Declare variables
	double lats[MAX_WAYPOINTS];
	double lons[MAX_WAYPOINTS];
	int count = 0;
	double routeLength = 0.0;
	FILE* file = fopen("GeoRoute.txt", "r");

	// Check if the file could be opened
	if (file == NULL)
	{
		printf("Could not open GeoRoute.txt\n");
		return 1;
	}

	// Read the waypoints from the file
	while (count < MAX_WAYPOINTS &&
		fscanf(file, "%lf,%lf", &lats[count], &lons[count]) == 2)
	{
		count++;
	}

	fclose(file);

	// Calculate and print the route length
	routeLength = getRouteLengthKm(lats, lons, count);
	printf("Number of waypoints: %d\n", count);
	printf("The route is %.2f km long.\n", routeLength);

	return 0;
}

double distanceKm(double lat1, double lon1, double lat2, double lon2)
{
	// Convert degrees to radians
	double phi1 = lat1 * M_PI / 180.0;
	double phi2 = lat2 * M_PI / 180.0;
	double deltaPhi = (lat2 - lat1) * M_PI / 180.0;
	double deltaLambda = (lon2 - lon1) * M_PI / 180.0;

	// Haversine formula
	double a = sin(deltaPhi / 2.0) * sin(deltaPhi / 2.0) +
		cos(phi1) * cos(phi2) *
		sin(deltaLambda / 2.0) * sin(deltaLambda / 2.0);
	double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));

	return EARTH_RADIUS_KM * c;
}

double getRouteLengthKm(const double lats[], const double lons[], int n)
{
	double sum = 0.0;
	int i = 0;

	// Add up the distances between neighbouring waypoints
	for (i = 0; i < n - 1; i++)
	{
		sum = sum + distanceKm(lats[i], lons[i], lats[i + 1], lons[i + 1]);
	}

	return sum;
}
