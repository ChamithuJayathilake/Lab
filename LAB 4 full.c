#define _USE_MATH_DEFINES
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>


#define EARTH_RADIUS_KM 6371.0
#define MAX_WAYPOINTS 100
#define NUM_LOCATIONS 7

double distanceKm(double lat1, double lon1, double lat2, double lon2);
double getRouteLengthKm(const double lats[], const double lons[], int n);
double getMaximumDistance(
	const double coords[][2], int n, int* indexA, int* indexB);

int main(void)
{
	// Part 1: route length (1-D arrays)
	double lats[MAX_WAYPOINTS];
	double lons[MAX_WAYPOINTS];
	int count = 0;
	double routeLength = 0.0;
	FILE* file = fopen("GeoRoute.txt", "r");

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
	printf("The route is %.2f km long.\n\n", routeLength);

	// Part 2: maximum distance (2-D arrays)
	const char* names[NUM_LOCATIONS] = {
		"HAW Hamburg",
		"Eiffel Tower",
		"Palma de Mallorca",
		"Las Vegas",
		"Copacabana",
		"Waikiki Beach",
		"Surfer's Paradise"
	};
	double coords[NUM_LOCATIONS][2] = {
		{ 53.557078, 10.023109 },
		{ 48.858363, 2.294481 },
		{ 39.562553, 2.661947 },
		{ 36.156214, -115.148736 },
		{ -22.971177, -43.182543 },
		{ 21.281004, -157.837456 },
		{ -28.002695, 153.431781 }
	};
	int indexA = 0;
	int indexB = 0;
	double maxDistance = 0.0;

	// Find the two locations which are furthest from each other
	maxDistance = getMaximumDistance(coords, NUM_LOCATIONS, &indexA, &indexB);

	// Print the result
	printf("%s and %s have the largest distance (%.2f km).\n",
		names[indexA], names[indexB], maxDistance);
	printf("You'd better not walk. Take a flight, instead.\n");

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

double getMaximumDistance(
	const double coords[][2], int n, int* indexA, int* indexB)
{
	double maxDistance = 0.0;
	double distance = 0.0;
	int i = 0;
	int j = 0;

	// Compare every pair of locations
	for (i = 0; i < n; i++)
	{
		for (j = i + 1; j < n; j++)
		{
			distance = distanceKm(coords[i][0], coords[i][1],coords[j][0], coords[j][1]);

			if (distance > maxDistance)
			{
				maxDistance = distance;
				*indexA = i;
				*indexB = j;
			}
		}
	}

	return maxDistance;
}
