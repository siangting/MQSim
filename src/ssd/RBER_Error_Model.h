#ifndef RBER_ERROR_MODEL_H
#define RBER_ERROR_MODEL_H

#include <cstdint>
#include "../sim/Sim_Defs.h"

#include "../nvm_chip/flash_memory/Physical_Page_Address.h"

namespace SSD_Components
{
	class RBER_Error_Model
	{
	public:
		static double calculate_rber(const NVM::FlashMemory::Physical_Page_Address& address, uint64_t pe_cycles, double retention_time_days, uint64_t read_count);
		static void inject_errors(uint64_t* data, unsigned int page_size_in_bytes, double rber);
	};
}

#endif // !RBER_ERROR_MODEL_H
