#include "StaffService.h"
#include "../../domain/do/staff/StaffDO.h"
#include "../../dao/staff/StaffDAO.h"
#include "../../../lib-common/include/SimpleDateTimeFormat.h"
#include "../../domain/do/staff/StaffOrgInfoDO.h"

StaffPageDTO::Wrapper StaffService::listAll(const StaffPageQuery::Wrapper& query)
{
	// 构建返回对象
	auto pages = StaffPageDTO::createShared();
	pages->pageIndex = query->pageIndex;
	pages->pageSize = query->pageSize;

	// 查询数据总条数
	StaffDAO dao;
	uint64_t count = dao.count(query);
	if (count <= 0)
	{
		return pages;
	}

	// 分页查询数据
	pages->total = count;
	pages->calcPages();

	list<StaffDO> result = dao.selectWithPage(query);
	// 逐行将DO转换成DTO
	for (StaffDO& sub : result)
	{
		auto dto = StaffDTO::createShared();
		ZO_STAR_DOMAIN_DO_TO_DTO(dto, sub, id, Id, name, Name, mobile, Mobile, state, State);
		pages->addData(dto);
	}
	return pages;
}



std::string StaffService::saveData(const StaffSaveDTO::Wrapper& dto)
{

	// 没传id:新增员工
	if (!dto->id || dto->id < 0) { // 与"参数校验"时判断方式一样

		// 组装staffDO数据
		StaffDO staffDoData;
		ZO_STAR_DOMAIN_DTO_TO_DO(staffDoData, dto, Name, name, Mobile, mobile, OrgId, orgId, 
			Gender, gender, Degree, degree, Birthday, birthday, School, school, HireDate, hireDate, 
			ClassFee, classFee, AssistantFee, assistantFee, Intro, intro, IsInner, isInner, IsManager, isManager);

		// 生成ID
		StaffDAO dao;
		uint64_t maxId = dao.getMaxStaffId(staffDoData.getTable());
		//string staffId = std::to_string(maxId + 1);// 当前新增员工的id，要保存下来，后续插入StaffOrgInfo时还要用
		uint64_t staffId = maxId + 1;
		staffDoData.setId(staffId);

		// 设置创建人
		staffDoData.setCreator(std::stoull(dto->getPayload()->getId()));
		// 设置创建时间
		staffDoData.setAddTime(SimpleDateTimeFormat::format());
		// 执行数据添加
		if (dao.insert(staffDoData) != 1) {
			return ""; // 插入失败
		}


		// 组装staffOrgInfoDo数据
		StaffOrgInfoDO staffOrgInfoDoData;
		ZO_STAR_DOMAIN_DTO_TO_DO(staffOrgInfoDoData, dto, PositionId, positionId);

		// 关联上方的员工
		staffOrgInfoDoData.setStaffId(staffId);

		// 生成ID
		uint64_t maxId2 = dao.getMaxStaffId(staffOrgInfoDoData.getTable());
		staffOrgInfoDoData.setId(maxId2 + 1);
		// 设置创建人
		staffOrgInfoDoData.setCreator(std::stoull(dto->getPayload()->getId()));
		// 设置创建时间
		staffOrgInfoDoData.setAddTime(SimpleDateTimeFormat::format());

		// 执行数据添加
		// 用StaffDAO即可，此处StaffDAO表示员工通用DAO，其insert是继承自BaseDAO的，而BaseDAO会根据传入的do，获取对应的"表"
		if (dao.insert(staffOrgInfoDoData) != 1) {
			return ""; // 插入失败
		}

		// 如果上方两个插入操作均成功，则返回员工id
		return std::to_string(staffDoData.getId());
	}
	else { // 传入了id:更新员工信息

		// 组装DO数据
		StaffDO staffDoData;
		ZO_STAR_DOMAIN_DTO_TO_DO(staffDoData, dto, Id, id, Name, name, Mobile, mobile, OrgId, orgId,
			Gender, gender, Degree, degree, Birthday, birthday, School, school, HireDate, hireDate,
			ClassFee, classFee, AssistantFee, assistantFee, Intro, intro, IsInner, isInner, IsManager, isManager);
		// 设置修改人
		staffDoData.setEditor(std::stoull(dto->getPayload()->getId()));
		// 设置修改时间
		staffDoData.setEditTime(SimpleDateTimeFormat::format());
		// 执行数据修改
		StaffDAO dao;
		if (dao.update(staffDoData) != 1) { // 失败
			return "";
		}



		// 组装staffOrgInfoDo数据
		StaffOrgInfoDO staffOrgInfoDoData;

		// 请求体中的id对应staffOrgInfo表的staffId; 此时还需要查询出staffOrgInfo表对应记录的主键id
		uint64_t mainId = dao.getMainIdByStaffId(std::to_string(dto->id), staffOrgInfoDoData.getTable());

		// 因为本框架的update实现会返回受影响的行数，上面staff中如果没有任何字段修改，但他百分百会更新"修改时间"; 但是stafforginfo表没有"修改时间",
		// 所以如果没有任何字段的修改，会返回0，会误认为"修改失败"; 所以此处加以逻辑判断
		uint64_t oldPositionId = dao.getOldPositionIdById(std::to_string(mainId), staffOrgInfoDoData.getTable());

		if (oldPositionId != dto->positionId) {
			// 数据不一样时，再update，防止触发底层返回 0 的坑
			
			// 请求体中的id对应staffOrgInfo表的staffId; 此时还需要查询出staffOrgInfo表对应记录的主键id
			ZO_STAR_DOMAIN_DTO_TO_DO(staffOrgInfoDoData, dto, StaffId, id, PositionId, positionId);
			//// 对应的员工id
			//staffOrgInfoDoData.setStaffId(dto->id);(等效于在ZO_STAR_DOMAIN_DTO_TO_DO中填入StaffId, id)
			// 由于mainId不是dto成员变量，所以不能用上方的宏，手动set到对应的DO对象中
			staffOrgInfoDoData.setId(mainId);

			// 执行数据修改
			if (dao.update(staffOrgInfoDoData) != 1) { // 失败
				return "";
			}
		}


		// 如果上方两个更新操作均成功，则返回员工id(保证返回不是空字符串就行)
		return std::to_string(dto->id);

	}


}
