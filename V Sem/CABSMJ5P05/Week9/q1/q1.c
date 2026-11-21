#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int get_offset_bits(uint32_t page_size){
	int bits = 0;
	uint32_t temp = page_size;
	while(temp>1){
		temp>>=1;
		bits++;
	}
	return bits;
}

void translate_address(uint32_t logical_address, uint32_t page_size){
	int offset_bits = get_offset_bits(page_size);
	uint32_t offset_mask = page_size - 1;
	uint32_t page_number = logical_address >> offset_bits;
	uint32_t page_offset = logical_address & offset_mask;
	
	printf("Logical address: 0x%08X\n", logical_address);
	printf("Page number: 0x%05X\n", page_number);
	printf("Page offset: 0x%03X\n", page_offset);
	
}


int main(void){
	int i;
	uint32_t page_size = 4096;
	uint32_t addresses[] = {0x0005F123, 0x00000FFF, 0x00001000, 0xABCD1234};
	int num_addresses = sizeof(addresses)/sizeof(addresses[0]);
	
	printf("Page size: %u\n", page_size);
	for(i = 0; i < num_addresses; i++){
		translate_address(addresses[i], page_size);
	}
	
	return 0;
}
