#include <stdint.h>
#include <stdio.h>

#include "mpack.h"

/*
 * Mock send method - In the real world, this would be a socket send
 */
void send(const char* buffer, size_t length) {
	for (size_t i = 0; i < length; i++) {
		printf("%x ", *(buffer + i));
	}
	printf("\n");
}

#define MTU 1500

int main() {
	// Init data
	uint32_t array[4321];
	for (size_t i = 0; i < sizeof(array); i++) {
		array[i] = (uint32_t)i;
	}

	char buffer[MTU];
	size_t bytes_remaining = sizeof(buffer);
	size_t serialized_length = 0;
	
	// stream-encode array into mpack and send out data
	// as its size reaches MTU
	for (size_t i = 0; i < sizeof(array); i++) {
		// TODO: Serialize array[i] into buffer using mpack
		if (bytes_remaining - serialized_length < 0) {
			send(buffer, sizeof(buffer) - bytes_remaining);
			bytes_remaining = sizeof(buffer);
		}
	}

	send(buffer, bytes_remaining); // Final flush
}

