#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
  // Help Flag Implementation
  if (argc == 2 &&
      (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0)) {
    printf("Simple File Encryption Tool\n");
    printf("Usage: %s <input_file> <output_file> <password>\n", argv[0]);
    printf("\nArguments:\n");
    printf("  <input_file>   Path to the file to encrypt/decrypt.\n");
    printf("  <output_file>  Path to save the result.\n");
    printf("  <password>     Password for encryption/decryption.\n");
    return 0;
  }

  if (argc != 4) {
    printf("Usage: %s <input_file> <output_file> <password>\n", argv[0]);
    printf("Use --help for more information.\n");
    return 1;
  }

  const char *input_path = argv[1];
  const char *output_path = argv[2];
  const char *password = argv[3];
  size_t password_len = strlen(password);

  if (password_len == 0) {
    printf("Error: Password cannot be empty.\n");
    return 1;
  }

  FILE *in_file = fopen(input_path, "rb");
  if (!in_file) {
    printf("Error: Cannot open input file '%s'.\n", input_path);
    return 1;
  }

  // Progress Bar: Get file size
  fseek(in_file, 0, SEEK_END);
  long file_size = ftell(in_file);
  rewind(in_file);

  FILE *out_file = fopen(output_path, "wb");
  if (!out_file) {
    printf("Error: Cannot open output file '%s' for writing.\n", output_path);
    fclose(in_file);
    return 1;
  }

  // Detect mode for display purposes
  const char *ext = strrchr(input_path, '.');
  if (ext && strcmp(ext, ".enc") == 0) {
    printf("Decrypting '%s' to '%s'...\n", input_path, output_path);
  } else {
    printf("Encrypting '%s' to '%s'...\n", input_path, output_path);
  }

  unsigned char buffer[BUFFER_SIZE];
  size_t bytes_read;
  size_t password_index = 0;
  long total_processed = 0;

  while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, in_file)) > 0) {
    for (size_t i = 0; i < bytes_read; i++) {
      buffer[i] ^= password[password_index % password_len];
      password_index++;
    }
    size_t bytes_written = fwrite(buffer, 1, bytes_read, out_file);
    if (bytes_written < bytes_read) {
      printf("\nError: Write error occurred.\n");
      fclose(in_file);
      fclose(out_file);
      return 1;
    }

    // Progress Bar Implementation
    total_processed += bytes_read;
    if (file_size > 0) {
      int progress = (int)((total_processed * 100) / file_size);
      printf("\rProgress: %d%%", progress);
    }
  }
  printf("\n");

  fclose(in_file);
  fclose(out_file);

  printf("Operation completed successfully.\n");
  return 0;
}
