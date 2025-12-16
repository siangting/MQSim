#ifndef PAGE_H
#define PAGE_H

#include "FlashTypes.h"
#include "../../sim/Sim_Defs.h"

namespace NVM
{
	namespace FlashMemory
	{
		
		struct PageMetadata
		{
			sim_time_type Written_time;
			LPA_type LPA;
		};

		class Page {
		public:
			Page()
			{
				Metadata.Written_time = 0;
				Metadata.LPA = NO_LPA;
			};
			
			PageMetadata Metadata;

			void Write_metadata(const PageMetadata& metadata)
			{
				this->Metadata.LPA = metadata.LPA;
				this->Metadata.Written_time = metadata.Written_time;
			}
			
			void Read_metadata(PageMetadata& metadata)
			{
				metadata.LPA = this->Metadata.LPA;
				metadata.Written_time = this->Metadata.Written_time;
			}
		};
	}
}

#endif // !PAGE_H
