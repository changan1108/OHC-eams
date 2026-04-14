#pragma once

#ifndef _STAFF_DAO_
#define _STAFF_DAO_
#include "BaseDAO.h"

#include "../../domain/query/staff/StaffQuery.h"
#include "../../domain/do/staff/StaffDO.h"
#include "StaffMapper.h"

/**
 * 数据库操作实现
 */
class StaffDAO : public BaseDAO
{
private:
	//************************************
	// Method:      staffPageQueryConditionBuilder
	// FullName:    StaffDAO::staffPageQueryConditionBuilder
	// Access:      private 
	// Returns:     std::string 返回条件SQL语句，即WHERE部分的语句
	// Parameter:   const StaffPageQuery::Wrapper& query 查询数据对象
	// Parameter:   SqlParams& params 存放查询数据的参数对象
	// Description: 查询条件构建器，根据StaffPageQuery对象动态构建查询条件相关参数
	//************************************
	inline std::string staffPageQueryConditionBuilder(const StaffPageQuery::Wrapper& query, SqlParams& params);


public:
	// 统计数据条数
	uint64_t count(const StaffPageQuery::Wrapper& query);
	// 分页查询数据
	std::list<StaffDO> selectWithPage(const StaffPageQuery::Wrapper& query);


	// 获取某表的最大ID
	uint64_t getMaxStaffId(const std::string& tableName);
	// 通过staff_id获取StaffOrgInfo表对应的记录主键id
	uint64_t getMainIdByStaffId(const std::string& staffId, const std::string& tableName);
	// 通过mainId查询旧的position_id字段
	uint64_t getOldPositionIdById(const std::string& mainId, const std::string& tableName);



};
#endif // !_STAFF_DAO_
