#include <stdint.h>
#include <stdio.h>

#include "mpack.h"

/*
 * Mock send method - In the real world, this would be a socket send
 */
void send(const char* buffer, size_t length) {
	for (size_t i = 0; i < length; i++) {
		printf("%02x ", (unsigned char)buffer[i]);
	}
	printf("\n");
}

/*
 * MPack flush callback
 */
static void mpack_flush_to_send(mpack_writer_t* writer, const char* buffer, size_t count) {
	send(buffer, count);
}

#define MTU 1500

int main() {
	// Init data
	uint32_t array[4321];
	size_t array_count = sizeof(array) / sizeof(array[0]);
	for (size_t i = 0; i < array_count; i++) {
		array[i] = (uint32_t)i;
	}

	char buffer[MTU];
	mpack_writer_t writer;
	
	// Initialize writer and set flush callback
	mpack_writer_init(&writer, buffer, MTU);
	mpack_writer_set_flush(&writer, mpack_flush_to_send);

	// Serialize array
	mpack_start_array(&writer, (uint32_t)array_count);
	for (size_t i = 0; i < array_count; i++) {
		mpack_write_u32(&writer, array[i]);
	}
	mpack_finish_array(&writer);

	// Finalize and check for errors
	mpack_error_t error = mpack_writer_destroy(&writer);
	if (error != mpack_ok) {
		fprintf(stderr, "MPack encoding failed with error: %s\n", mpack_error_to_string(error));
		return 1;
	}

	return 0;
}
