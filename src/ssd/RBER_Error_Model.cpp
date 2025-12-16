#include "RBER_Error_Model.h"
#include <cmath>
#include <random>
#include "../utils/RandomGenerator.h"

namespace SSD_Components
{
	// Coefficients for the RBER model (these can be made configurable)
	const double RBER_A = 1e-4;
	const double RBER_B = 0.005;
	const double RBER_C = 1e-7;
	const double RBER_D = 1e-9;

	double RBER_Error_Model::calculate_rber(const NVM::FlashMemory::Physical_Page_Address& address, uint64_t pe_cycles, double retention_time_days, uint64_t read_count)
	{
		// A simple RBER model: RBER = A * exp(B * P/E) + C * retention_days + D * read_count
		double rber = RBER_A * exp(RBER_B * pe_cycles) + RBER_C * retention_time_days + RBER_D * read_count;

		// If shadow programming is enabled, odd pages have lower RBER due to less interference
		if (address.PageID % 2 != 0) {
			rber *= 0.5; // Apply a 50% RBER reduction for odd pages
		}

		return rber;
	}

	void RBER_Error_Model::inject_errors(uint64_t* data, unsigned int page_size_in_bytes, double rber)
	{
		uint64_t total_bits = (uint64_t)page_size_in_bytes * 8;
		uint64_t expected_errors = (uint64_t)(rber * total_bits);

		if (expected_errors == 0) {
			return;
		}

		Utils::RandomGenerator random_generator(time(NULL));
		for (uint64_t i = 0; i < expected_errors; i++) {
			uint64_t bit_to_flip = random_generator.Uniform_ulong(0, total_bits - 1);
			uint64_t byte_index = bit_to_flip / 8;
			uint8_t bit_index = bit_to_flip % 8;

			// The data is stored as uint64_t, so we need to adjust the index
			uint64_t* data_ptr = (uint64_t*)data;
			uint64_t uint64_index = byte_index / 8;
			uint64_t byte_in_uint64_index = byte_index % 8;
			
			uint8_t* byte_ptr = (uint8_t*)&data_ptr[uint64_index];
			byte_ptr[byte_in_uint64_index] ^= (1 << bit_index);
		}
	}
}
