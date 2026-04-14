#pragma once

#ifndef _STAFFDTO_H_
#define _STAFFDTO_H_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)


/**
 * 保存员工参数对象
 */
class StaffSaveDTO : public oatpp::DTO
{
	DTO_INIT(StaffSaveDTO, DTO);

	// 各类型对应DO，保证可以由DTO转换到DO
	// id
	API_DTO_FIELD_REQUIRE(UInt64, id, ZH_WORDS_GETTER("saveEmp.dto.id"), false); // 可选，新增不用传

	// 姓名
	API_DTO_FIELD_REQUIRE(String, name, ZH_WORDS_GETTER("saveEmp.dto.name"), true);
	// 电话/登录账号
	API_DTO_FIELD_REQUIRE(String, mobile, ZH_WORDS_GETTER("saveEmp.dto.mobile"), true);
	// 所属机构
	API_DTO_FIELD_REQUIRE(UInt64, orgId, ZH_WORDS_GETTER("saveEmp.dto.orgId"), true);
	// 所属职位
	API_DTO_FIELD_REQUIRE(UInt64, positionId, ZH_WORDS_GETTER("saveEmp.dto.positionId"), true); // 对应StaffOrgInfoDO，其他的对应StaffDO
	// 性别
	API_DTO_FIELD_REQUIRE(Int32, gender, ZH_WORDS_GETTER("saveEmp.dto.gender"), true);
	// 学历
	API_DTO_FIELD_REQUIRE(Int32, degree, ZH_WORDS_GETTER("saveEmp.dto.degree"), false);
	// 生日
	API_DTO_FIELD_REQUIRE(String, birthday, ZH_WORDS_GETTER("saveEmp.dto.birthday"), false);
	// 毕业学校
	API_DTO_FIELD_REQUIRE(String, school, ZH_WORDS_GETTER("saveEmp.dto.school"), false);
	// 入职日期
	API_DTO_FIELD_REQUIRE(String, hireDate, ZH_WORDS_GETTER("saveEmp.dto.hireDate"), false);
	// 上课费
	API_DTO_FIELD_REQUIRE(Float64, classFee, ZH_WORDS_GETTER("saveEmp.dto.classFee"), false);
	// 助教费
	API_DTO_FIELD_REQUIRE(Float64, assistantFee, ZH_WORDS_GETTER("saveEmp.dto.assistantFee"), false);
	// 简介
	API_DTO_FIELD_REQUIRE(String, intro, ZH_WORDS_GETTER("saveEmp.dto.intro"), false);
	// 是否是内部人员
	API_DTO_FIELD_REQUIRE(Int32, isInner, ZH_WORDS_GETTER("saveEmp.dto.isInner"), false); 
	// 是否是管理者
	API_DTO_FIELD_REQUIRE(Int32, isManager, ZH_WORDS_GETTER("saveEmp.dto.isManager"), false);
	// 状态
	API_DTO_FIELD_REQUIRE(Int32, state, ZH_WORDS_GETTER("saveEmp.dto.state"), false);

	// 关联一个PayloadDTO负载数据对象
	CC_SYNTHESIZE(const PayloadDTO*, _payload, Payload);

public:
	// 数据校验
	// 对上方必传字段进行校验
	std::string validate()
	{
		if (!name || name->empty())
			return "age invalidate.";
		if (!mobile || mobile->empty())
			return "mobile invalidate.";
		if (!gender || gender < 0)
			return "gender invalidate.";
		if (!orgId || orgId < 0)
			return "orgId invalidate.";
		if (!positionId || positionId < 0)
			return "positionId invalidate.";
		return "";
	}
};


/*
	员工数据传输对象
 */
class StaffDTO : public StaffSaveDTO {

	DTO_INIT(StaffDTO, StaffSaveDTO);

};

/**
 * 员工列表分页传输对象
 */
class StaffPageDTO : public PageDTO<StaffDTO::Wrapper>
{
	DTO_INIT(StaffPageDTO, PageDTO<StaffDTO::Wrapper>);

};


#include OATPP_CODEGEN_END(DTO)
#endif // _STAFFDTO_H_
