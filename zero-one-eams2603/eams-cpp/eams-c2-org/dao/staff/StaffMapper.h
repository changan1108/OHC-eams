#pragma once

#ifndef _STAFF_MAPPER_
#define _STAFF_MAPPER_

#include "Mapper.h"
#include "../../domain/do/Staff/StaffDO.h"

/**
 * staff表字段匹配映射
 */
class StaffMapper : public Mapper<StaffDO>
{
public:
	StaffDO mapper(ResultSet* resultSet) const override
	{
		StaffDO data;
		data.setId(resultSet->getUInt64(1));
		data.setName(resultSet->getString(2));
		data.setMobile(resultSet->getString(3));
		data.setState(resultSet->getInt(4));
		return data;
	}
};

/**
 * staff表字段匹配映射-创建智能指针对象
 */
class PtrStaffMapper : public Mapper<PtrStaffDO>
{
public:
	PtrStaffDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<StaffDO>();
		data->setId(resultSet->getUInt64(1));
		data->setName(resultSet->getString(2));
		data->setMobile(resultSet->getString(3));
		data->setState(resultSet->getInt(4));
		return data;
	}
};

#endif // !_STAFF_MAPPER_