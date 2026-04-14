#pragma once


#ifndef _STAFF_VO_
#define _STAFF_VO_

#include "../../GlobalInclude.h"
#include "../../dto/staff/StaffDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * 示例显示JsonVO，用于响应给客户端的Json对象
 */
class StaffJsonVO : public JsonVO<StaffDTO::Wrapper> {
	DTO_INIT(StaffJsonVO, JsonVO<StaffDTO::Wrapper>);
};

/**
 * 示例分页显示JsonVO，用于响应给客户端的Json对象
 */
class StaffPageJsonVO : public JsonVO<StaffPageDTO::Wrapper> {
	DTO_INIT(StaffPageJsonVO, JsonVO<StaffPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_STAFF_VO_