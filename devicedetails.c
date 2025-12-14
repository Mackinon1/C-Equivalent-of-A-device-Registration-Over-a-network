#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure (like a Java class)

typedef struct {
    char* deviceID;
    char* internalStatus;
    char*encryptionkey;
    } NetworkDevice;

//the construction function
NetworkDevice* createNetworkDevice(const char* deviceId, const char* key) {
    NetworkDevice* device = (NetworkDevice*) malloc(sizeof(NetworkDevice));
    device->deviceId = strdup(deviceId);
    device->internalStatus = strdup("ok");
    device->encryptionKey = strdup(key);
    return device;
}

//the "reboot" equivalebt
void reboot(NetworkDevice* device) {
    printf("%s is rebooting...\n", device->deviceId);
    free(device->internalStatus);
    device->internalStatus = strdup("rebooting");
    free(device->internalStatus);
    device->internalStatus = strdup("ok");
}

// "diagnostics" method
char* diagnostics(NetworkDevice* device) {
    static char buffer[256];
    snprintf(buffer, sizeof(buffer), "%s status: %s", device->deviceId, device->internalStatus);
    return buffer;
}

// "encryptData" method (private in Java, local static function in C)
static char* encryptData(NetworkDevice* device, const char* data) {
    static char buffer[256];
    snprintf(buffer, sizeof(buffer), "%s-%s", data, device->encryptionKey);
    return buffer;
}

// "secureSend" method
char* secureSend(NetworkDevice* device, const char* payload) {
    return encryptData(device, payload);
}

// Destructor function
void destroyNetworkDevice(NetworkDevice* device) {
    free(device->deviceId);
    free(device->internalStatus);
    free(device->encryptionKey);
    free(device);
}

// main function (like public static void main)
int main() {
    NetworkDevice* router = createNetworkDevice("R1", "secret123");

    printf("%s\n", router->deviceId);
    reboot(router);

    printf("%s\n", router->internalStatus);
    printf("%s\n", diagnostics(router));

    printf("%s\n", secureSend(router, "payload"));

    destroyNetworkDevice(router);
    return 0;
}
