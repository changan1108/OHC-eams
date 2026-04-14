#pragma once


#ifndef _STAFF_SERVICE_
#define _STAFF_SERVICE_

#include "domain/dto/staff/StaffDTO.h"
#include "domain/query/staff/StaffQuery.h"


/**
 * 示例服务实现，演示基础的示例服务实现
 */
class StaffService
{
public:
	// 分页查询所有数据
	StaffPageDTO::Wrapper listAll(const StaffPageQuery::Wrapper& query);

	// 保存数据
	std::string saveData(const StaffSaveDTO::Wrapper& dto);

};
#endif// !_STAFF_SERVICE_
