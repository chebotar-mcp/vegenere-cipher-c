#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define ALPHABET_SIZE 26
#define ASCII_LOWER_START 97

void encrypt(char* ptext, size_t ptext_size, char* key, size_t key_size, char* ctext);
void decrypt(char* ctext, int ctext_size, char* key, char* ptext);
void print_title(void);
void interactive_mode(void);
char* input(void);
void only_letters(char *string);


long flen(char *source_file)
{
    FILE* file = fopen(source_file, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: cannot open the file.\n");
        fclose(file);
        exit(1);
    }
    fseek(file, 0, SEEK_END);
    long pos = ftell(file);
    
    while (pos > 0) {
        fseek(file, pos - 1, SEEK_SET);
        int ch = fgetc(file);
        if (!isspace(ch)) {
            fclose(file);
            return pos;
        }
        pos--;
    }
    fclose(file);
    return 0;
}

void file_read(char* buffer, char* source_file, size_t file_size)
{
        FILE* file = fopen(source_file, "r");
        if (file == NULL) {
            fprintf(stderr, "Error: cannot open the file.\n");
            fclose(file);
            exit(1);
        }
        size_t bytes_read = fread(buffer, 1, file_size, file);
        if (bytes_read !=file_size) {
            fprintf(stderr, "Error: reading file failed.\n");
            fclose(file);
            exit(1);
        }
        buffer[file_size] = '\0';
        fclose(file);
}


int main(int argc, char *argv[])
{
    if (argc == 1) {
        interactive_mode();
        return 0;
    }

    // ./main -e pfile.txt -k kfile.txt
    else if (strcmp(argv[1], "-e") == 0) {
        if (argc == 5 && (strcmp(argv[1], "-e") == 0) && (strcmp(argv[3], "-k") == 0)) {
            
            size_t pfile_size = flen(argv[2]);
            size_t kfile_size = flen(argv[4]);
            
            printf("%d, %d\n", pfile_size, kfile_size);

            size_t ptext_size = pfile_size;
            size_t key_size = kfile_size;

            char ptext[ptext_size];
            char key[key_size];
            
            file_read(ptext, argv[2], pfile_size);
            file_read(key, argv[4], kfile_size);

            // work with encrypting

            char ctext[ptext_size + 1];
            encrypt(ptext, ptext_size, key, key_size, ctext);
            
            printf("%s\n", ctext);


            return 0;
        }
        else {
            fprintf(stderr, "Error, incorrect using of \"-e\" flag, use \"-h\" to learn more.");
        }
    }

    else if (strcmp(argv[1], "-d") == 0) {
        
    }
}



// encrypt
void encrypt(char* ptext, size_t ptext_size, char* key, size_t key_size, char *ctext)
{
    only_letters(key);
    
    int ctext_idx = 0;

    int pt_gaps = 0;

	// status output
	//printf("Your plaintext is: \"%s\"\n", ptext);
	//printf("Your key is: \"%s\"\n", key);
	
    // main cycle
	for(int ptext_idx = 0; ptext_idx < ptext_size; ptext_idx++) {
        
        char pt_symbol = ptext[ptext_idx];

        if(isalpha((unsigned char) pt_symbol)) {
            int pt_symbol_num = 0;
            char pt_symbol_lower = tolower(pt_symbol);

            int key_idx = (ptext_idx - pt_gaps) % key_size;
            
            char key_symbol = tolower(key[key_idx]);
            int key_symbol_num = 0; 

            pt_symbol_num = pt_symbol_lower - ASCII_LOWER_START;
            key_symbol_num = key_symbol - ASCII_LOWER_START;
            
            int ctext_symbol_idx = (pt_symbol_num + key_symbol_num) % ALPHABET_SIZE;
            char ctext_symbol = ctext_symbol_idx + ASCII_LOWER_START;

            if(isupper(pt_symbol)) {
                ctext_symbol = toupper(ctext_symbol);
            }
            
            ctext[ctext_idx] = ctext_symbol;
            ctext_idx++;
        }
        else {
            pt_gaps++;
            ctext[ctext_idx] = pt_symbol;
            ctext_idx++; 
        }
	}
    ctext[ctext_idx] = '\0';
}


// decrypt
void decrypt(char* ctext, int ctext_size, char* key, char* ptext)
{
    only_letters(key);
    int key_size = strlen(key);
        
    int ptext_idx = 0;

    int ct_gaps = 0;

    // status output
    //printf("Your ciphertext is: \"%s\"\n", ctext);
    //printf("Your key is: \"%s\"\n", key);
    
    // main cycle
    for(int ctext_idx = 0; ctext_idx < ctext_size; ctext_idx++) {
        
        char ct_symbol = ctext[ctext_idx];

        if(isalpha((unsigned char) ct_symbol)) {
            char ct_symbol_lower = tolower(ct_symbol);
            int ct_symbol_num = ct_symbol_lower - ASCII_LOWER_START;

            int key_idx = (ctext_idx - ct_gaps) % key_size;
            char key_symbol_lower = tolower(key[key_idx]);
            int key_symbol_num = key_symbol_lower - ASCII_LOWER_START;
            
            int ptext_symbol_idx = (ct_symbol_num - key_symbol_num + ALPHABET_SIZE) % ALPHABET_SIZE;
            char ptext_symbol = ptext_symbol_idx + ASCII_LOWER_START;

            if(isupper(ct_symbol)) {
                ptext_symbol = toupper(ptext_symbol);
            }

            ptext[ptext_idx] = ptext_symbol;
            ptext_idx++;
        }
        else {
            ct_gaps++;
            ptext[ptext_idx] = ct_symbol;
            ptext_idx++;
        }
    }
    ptext[ptext_idx] = '\0';
}

// prints title
void print_title(void) 
{
	printf("------------------------------------\n");
	printf("| VEGENERE CIPHER INCODER. v.1.3.0 |\n");
	printf("------------------------------------\n");
}

// interactive mode
void interactive_mode(void)
{
    char answer;

	print_title();
    
    do {  
        printf("Would you like to encrypt(e) or decrypt(d) your text?\n>> ");
        
        answer = getchar();
        while(getchar() != '\n');

        if(answer == 'e') {
	       
            printf("Enter the plaintext: ");
	        char* ptext = input();
	        printf("Enter the key: ");
	        char* key = input();

            size_t ptext_size = strlen(ptext);
            size_t key_size = strlen(key);
            char ctext[ptext_size + 1];
            encrypt(ptext, ptext_size, key, key_size, ctext);

            printf("%s\n", ctext);
        }
        else if(answer == 'd') {
            printf("Enter the ciphertext: ");
            char* ctext = input();
            printf("Enter the key: ");
            char* key = input();

            int ctext_size = strlen(ctext);
            char ptext[ctext_size + 1];
            decrypt(ctext, ctext_size, key, ptext);
            
            printf("%s\n", ptext);
        }
    } while(answer != EOF && answer != 'q');
}


// input
char* input(void) 
{
	int ch;
	int size = 6;
	int idx = 0;

	char* buffer = malloc(size * sizeof(char));
	if(buffer == NULL) {
		return NULL;
	}

	while((ch = getchar()) != '\n' && ch != EOF) {
		if((idx + 1) >= size) {
			size *= 2;
			char* new_buffer = realloc(buffer, size * sizeof(char));
			if(new_buffer == NULL) {
				free(buffer);
				return NULL;
			}
			buffer = new_buffer;
		}
		buffer[idx] = ch;
		idx++;
	}
	buffer[idx] = '\0';
	return buffer;
}


// deletes from string everything, except letters
void only_letters(char *string)
{
        int write_index = 0;
        for(int i = 0; string[i] != '\0'; i++) {
                if(isalpha((unsigned char)string[i])) {
                        string[write_index] = string[i];
                        write_index++;
                }
        }
        string[write_index] = '\0';
}
