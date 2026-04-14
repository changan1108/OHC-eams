#pragma once

#ifndef _STAFF_QUERY_
#define _STAFF_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 员工列表分页查询对象
 */
class StaffPageQuery : public PageQuery {
	DTO_INIT(StaffPageQuery, PageQuery);

	// "当前页码"和"每页条数"均继承自PageQuery


	// 姓名
	API_DTO_FIELD_REQUIRE(String, name, ZH_WORDS_GETTER("getEmpList.query.name"), false);

	// 手机号
	API_DTO_FIELD_REQUIRE(String, mobile, ZH_WORDS_GETTER("getEmpList.query.mobile"), false);

	// 状态
	API_DTO_FIELD_REQUIRE(Int32, state, ZH_WORDS_GETTER("getEmpList.query.state"), false);
};
//class StaffPageQuery : public oatpp::DTO {
//	DTO_INIT(StaffPageQuery, DTO);
//
//
//	
//	//API_DTO_FIELD_REQUIRE(UInt64, pageIndex, ZH_WORDS_GETTER("getEmpList.query.pageIndex"), true);
//	API_DTO_FIELD(UInt64, pageIndex, ZH_WORDS_GETTER("getEmpList.query.pageIndex"), true, 1);
//
//	
//	//API_DTO_FIELD_REQUIRE(UInt64, pageSize, ZH_WORDS_GETTER("getEmpList.query.pageSize"), true);
//	API_DTO_FIELD(UInt64, pageSize, ZH_WORDS_GETTER("getEmpList.query.pageSize"), true, 10);
//
//
//	API_DTO_FIELD_REQUIRE(String, name, ZH_WORDS_GETTER("getEmpList.query.name"), false);
//
//	
//	API_DTO_FIELD_REQUIRE(String, mobile, ZH_WORDS_GETTER("getEmpList.query.mobile"), false);
//	
//	
//	API_DTO_FIELD_REQUIRE(Int32, state, ZH_WORDS_GETTER("getEmpList.query.state"), false);
//};
#include OATPP_CODEGEN_END(DTO)
#endif // !_STAFF_QUERY_