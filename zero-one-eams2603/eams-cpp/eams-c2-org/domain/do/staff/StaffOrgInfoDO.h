#pragma once

#ifndef _STAFFORGINFODO_H_
#define _STAFFORGINFODO_H_

#include "domain/GlobalInclude.h"
#include "BaseDO.h"



/**
 * 员工组织数据实体（完整版，匹配staff_orginfo表所有字段）
 */
class StaffOrgInfoDO : public BaseDO
{
	MYSQL_SYNTHESIZE(uint64_t, id, Id); // 主键ID
	MYSQL_SYNTHESIZE(uint64_t, staffId, StaffId); // 员工ID
	MYSQL_SYNTHESIZE(uint64_t, orgId, OrgId); // 所属机构ID
	MYSQL_SYNTHESIZE(uint64_t, groupId, GroupId); // 所属集团ID
	MYSQL_SYNTHESIZE(uint64_t, comId, ComId); // 所属公司ID
	MYSQL_SYNTHESIZE(uint64_t, dptId, DptId); // 所属部门ID
	MYSQL_SYNTHESIZE(uint64_t, positionId, PositionId); // 所属职位ID
	MYSQL_SYNTHESIZE(int, deleted, Deleted); // 删除标记 
	MYSQL_SYNTHESIZE(string, addTime, AddTime); // 创建时间
	MYSQL_SYNTHESIZE(uint64_t, creator, Creator); // 创建者
	MYSQL_SYNTHESIZE(string, idPath, IdPath); // id全路径

public:
	StaffOrgInfoDO() : BaseDO("staff_orginfo")
	{
		MYSQL_ADD_FIELD_PK("id", "ull", id);
		MYSQL_ADD_FIELD("staff_id", "ull", staffId);
		MYSQL_ADD_FIELD("org_id", "ull", orgId);
		MYSQL_ADD_FIELD("group_id", "ull", groupId);
		MYSQL_ADD_FIELD("com_id", "ull", comId);
		MYSQL_ADD_FIELD("dpt_id", "ull", dptId);
		MYSQL_ADD_FIELD("position_id", "ull", positionId);
		MYSQL_ADD_FIELD("deleted", "i", deleted);
		MYSQL_ADD_FIELD("add_time", "s", addTime);
		MYSQL_ADD_FIELD("creator", "ull", creator);
		MYSQL_ADD_FIELD("id_path", "s", idPath);
	}
};

typedef std::shared_ptr<StaffOrgInfoDO> PtrStaffOrgInfoDO;

#endif