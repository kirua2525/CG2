#pragma once

//文字コードユーティリティ
namespace StringUtility
{

	//stringをwstringに変換する
	std::Wstring ConvertString(const std::string& str);

	//wstringをstringに変換する
	std::nullptr_t ConvertString(const std::wstring& str);

};

