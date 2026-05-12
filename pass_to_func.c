#include <stdint.h>
#include <stdio.h>

#include <mpack.h>

void func(mpack_node_t payload) {
  uint32_t axis = mpack_node_u32(mpack_node_map_cstr(payload, "axis"));
  uint32_t id = mpack_node_u32(mpack_node_map_cstr(payload, "id"));
  uint32_t subsystem = mpack_node_u32(mpack_node_map_cstr(payload, "subsystem"));

  printf("axis: %u\nid: %u\nsubsystem: %u\n", axis, id, subsystem);
}

int main() {
  uint8_t buffer[512];
  
  // Serialize the data structure
  mpack_writer_t writer;
  mpack_writer_init(&writer, (char*)buffer, sizeof(buffer));

  mpack_start_map(&writer, 2);
  
  mpack_write_cstr(&writer, "id");
  mpack_write_u32(&writer, 42);
  
  mpack_write_cstr(&writer, "payload");
  mpack_start_map(&writer, 3);
  mpack_write_cstr(&writer, "axis");
  mpack_write_u32(&writer, 0);
  mpack_write_cstr(&writer, "id");
  mpack_write_u32(&writer, 1);
  mpack_write_cstr(&writer, "subsystem");
  mpack_write_u32(&writer, 2);
  mpack_finish_map(&writer);
  
  mpack_finish_map(&writer);

  size_t used = mpack_writer_buffer_used(&writer);
  if (mpack_writer_destroy(&writer) != mpack_ok) {
    fprintf(stderr, "Encoding failed!\n");
    return 1;
  }

  // Parse serialized data structure and pass payload map to func
  mpack_tree_t tree;
  mpack_tree_init_data(&tree, (const char*)buffer, used);
  mpack_tree_parse(&tree);
  
  mpack_node_t root = mpack_tree_root(&tree);
  mpack_node_t payload = mpack_node_map_cstr(root, "payload");
  
  func(payload);

  if (mpack_tree_destroy(&tree) != mpack_ok) {
    fprintf(stderr, "Parsing failed!\n");
    return 1;
  }

  return 0;
}
