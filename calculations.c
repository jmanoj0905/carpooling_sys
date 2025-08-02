#include <math.h>

#define RADIUS_OF_EARTH 6371
#define DEG_TO_RAD(deg) ((deg) * (3.1415926 / 180))

double calcDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = DEG_TO_RAD(lat2 - lat1);
    double dLon = DEG_TO_RAD(lon2 - lon1);
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(DEG_TO_RAD(lat1)) * cos(DEG_TO_RAD(lat2)) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = RADIUS_OF_EARTH * c;
    return distance;
}
