#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char city[40];
    char key[] = "YOUR_API_KEY";
    char cmd[300];
    char data[6000];

    FILE *fp;

    printf("Enter city name: ");
    scanf("%s", city);

    sprintf(cmd,
    "curl -s \"https://api.openweathermap.org/data/2.5/weather?q=%s&appid=%s&units=metric\"",
    city, key);

    fp = popen(cmd, "r");

    if (fp == NULL)
    {
        printf("Error\n");
        return 0;
    }

    fread(data, 1, sizeof(data), fp);
    pclose(fp);

    char *t = strstr(data, "\"temp\":");
    char *w = strstr(data, "\"main\":\"");

    if (t == NULL || w == NULL)
    {
        printf("City not found\n");
        return 0;
    }

    float temp;
    char weather[20];

    sscanf(t, "\"temp\":%f", &temp);
    sscanf(w, "\"main\":\"%[^\"]\"", weather);

    printf("\nCity: %s\n", city);
    printf("Temperature: %.1f C\n", temp);
    printf("Weather: %s\n", weather);

    return 0;
}
