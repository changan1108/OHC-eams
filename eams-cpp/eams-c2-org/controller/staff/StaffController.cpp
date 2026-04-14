#include "stdafx.h"
#include "StaffController.h"



StaffPageJsonVO::Wrapper StaffController::executeGetEmpList(const StaffPageQuery::Wrapper& query)
{

	// 查询数据
	auto result = StaffService().listAll(query);
	// 响应结果
	auto jvo = StaffPageJsonVO::createShared();
	jvo->success(result);
	return jvo;

}

StringJsonVO::Wrapper StaffController::executeSaveEmp(const StaffSaveDTO::Wrapper& dto, const PayloadDTO& payload)
{
	
	// 定义返回数据对象
	auto jvo = StringJsonVO::createShared();

	// 参数校验
	std::string errmsg = dto->validate();
	if (errmsg != "")
	{
		jvo->init(errmsg, RS_PARAMS_INVALID);
		return jvo;
	}

	// 执行数据新增
	dto->setPayload(&payload);
	std::string id = StaffService().saveData(dto);
	if (id != "") {
		jvo->success(id);
	}
	else
	{
		jvo->fail("");
	}
	//响应结果
	return jvo;

}
