#include "StaffDAO.h"



std::string StaffDAO::staffPageQueryConditionBuilder(const StaffPageQuery::Wrapper& query, SqlParams& params)
{
	stringstream sqlCondition;
	sqlCondition << " WHERE 1=1";
	if (query->name) {

		sqlCondition << " AND `name`=?";
		SQLPARAMS_PUSH(params, "s", std::string, query->name.getValue(""));
	}
	if (query->mobile) {

		sqlCondition << " AND mobile=?";
		SQLPARAMS_PUSH(params, "s", std::string, query->mobile.getValue(""));
	}
	if (query->state) {

		sqlCondition << " AND state=?";
		SQLPARAMS_PUSH(params, "i", int, query->state.getValue(1));
	}
	return sqlCondition.str();
}

uint64_t StaffDAO::count(const StaffPageQuery::Wrapper& query)
{
	SqlParams params;
	string sql = "SELECT COUNT(*) FROM staff ";
	// 构建查询条件
	sql += staffPageQueryConditionBuilder(query, params);
	// 执行查询
	return sqlSession->executeQueryNumerical(sql, params);
}

std::list<StaffDO> StaffDAO::selectWithPage(const StaffPageQuery::Wrapper& query)
{
	SqlParams params;
	string sql = "SELECT id,name,mobile,state FROM staff ";
	// 构建查询条件
	sql += staffPageQueryConditionBuilder(query, params);
	// 构建排序语句
	sql += " ORDER BY IFNULL(`edit_time`, `add_time`) DESC, `id` DESC ";
	// 构建分页条件
	sql += " LIMIT " + std::to_string(((query->pageIndex - 1) * query->pageSize)) + "," + std::to_string(query->pageSize);

	// 执行查询
	return sqlSession->executeQuery<StaffDO>(sql, StaffMapper(), params);
}

uint64_t StaffDAO::getMaxStaffId(const std::string& tableName)
{
	
	auto sql = "SELECT MAX(id) FROM " + tableName;
	return sqlSession->executeQueryNumerical(sql);
	
}

uint64_t StaffDAO::getMainIdByStaffId(const std::string& staffId, const std::string& tableName)
{
	auto sql = "SELECT id FROM " + tableName + " WHERE staff_id = '" + staffId + "' LIMIT 1";
	return sqlSession->executeQueryNumerical(sql);
}

uint64_t StaffDAO::getOldPositionIdById(const std::string& mainId, const std::string& tableName)
{
	// 查询 position_id，条件是主键 id
	auto sql = "SELECT position_id FROM " + tableName + " WHERE id = '" + mainId + "' LIMIT 1";
	return sqlSession->executeQueryNumerical(sql);
}
