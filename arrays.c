#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "mpack.h"

int main() {
    char buffer[512];
    mpack_writer_t writer;
    mpack_writer_init(&writer, buffer, sizeof(buffer));

    mpack_start_map(&writer, 4);

    mpack_write_cstr(&writer, "axis");
    mpack_write_u16(&writer, 0);

    mpack_write_cstr(&writer, "id");
    mpack_write_u32(&writer, 1);

    mpack_write_cstr(&writer, "instance");
    mpack_write_u16(&writer, 0);

    // payload is an array with 1 binary data element.
    mpack_write_cstr(&writer, "payload");
    mpack_start_array(&writer, 1);
    const char payload_data = 0x42;
    mpack_write_bin(&writer, &payload_data, 1);
    mpack_finish_array(&writer);

    mpack_finish_map(&writer);

    // Get used size before destroying the writer
    size_t size = mpack_writer_buffer_used(&writer);

    mpack_error_t error = mpack_writer_destroy(&writer);
    if (error != mpack_ok) {
        printf("Encoding failed: %s\n", mpack_error_to_string(error));
        return 1;
    }

    printf("Encoded size: %zu bytes\n", size);

    // Print encoded bytes in hex
    printf("Encoded data: ");
    for (size_t i = 0; i < size; ++i) {
        printf("%02x ", (unsigned char)buffer[i]);
    }
    printf("\n");

    // Decoding
    printf("\nDecoding:\n");
    mpack_reader_t reader;
    mpack_reader_init_data(&reader, buffer, size);

    const char* keys[] = {"axis", "id", "instance", "payload"};
    bool found[4] = {0};
    
    mpack_tag_t tag = mpack_read_tag(reader);
    uint32_t count = mpack_tag_map_count(&tag);
    for (uint32_t i = 0; i < count; ++i) {
        tag = mpack_read_tag(reader);
        uint32_t length = mpack_tag_str_length(&tag);
        const char* data = mpack_read_bytes_inplace(reader, length);
        size_t index;
        for (index, index < 4; index++) {
          if memcmp()
        }


        switch (index) {
            case 0: { // axis
                uint16_t axis = mpack_expect_u16(&reader);
                printf("axis: %u\n", axis);
                break;
            }
            case 1: { // id
                uint32_t id = mpack_expect_u32(&reader);
                printf("id: %u\n", id);
                break;
            }
            case 2: { // instance
                uint16_t instance = mpack_expect_u16(&reader);
                printf("instance: %u\n", instance);
                break;
            }
            case 3: { // payload
                uint32_t array_size = mpack_expect_array(&reader);
                printf("payload (array size %u):\n", array_size);
                
                for (uint32_t j = 0; j < array_size; ++j) {

                    mpack_tag_t tag = mpack_read_tag(&reader);
                  
                    uint32_t bin_size = mpack_expect_bin(&reader);
                    
                    printf("  item %u (size %u): ", j, bin_size);
                    
                    const char* bytes = mpack_read_bytes_inplace(&reader, bin_size);
                    
                    for (uint32_t k = 0; k < bin_size; ++k) {
                        printf("%02x ", (unsigned char)*(bytes + k));
                    }
                    
                    printf("\n");
                    mpack_done_bin(&reader);
                }
                
                mpack_done_array(&reader);
                break;
            }
            default:
                mpack_discard(&reader);
                break;
        }
    }
    mpack_done_map(&reader);

    error = mpack_reader_destroy(&reader);
    if (error != mpack_ok) {
        printf("Decoding failed: %s\n", mpack_error_to_string(error));
        return 1;
    }

    return 0;
}
