#pragma once                // 头文件保护，确保只被编译一次，防止重复包含

namespace Debug             // 命名空间，封装调试函数，避免和其他模块同名函数冲突
{
	// static：内部链接，头文件被多个 cpp 包含时各自一份，避免重复定义报错
	static void Print(const FString& Msg, const FColor& Color = FColor::MakeRandomColor(), int32 InKey = -1)
		// const FString&：常量引用传参，不拷贝字符串；后两个是默认参数，调用时可省略
	{
		if (GEngine)  // GEngine 是全局引擎指针，先判空，无引擎环境（如命令行工具）下可能为空
		{
			// 屏幕打印：参数依次为 Key、显示时长(秒)、颜色、消息；同 Key 会刷新同一行，-1 则每次新增一行
			GEngine->AddOnScreenDebugMessage(InKey, 7.0f, Color, Msg);
			// 同时写入日志文件；LogTemp 是临时日志分类，Warning 是日志级别
			// TEXT() 把字符串转成 TCHAR 宽字符；*Msg 对 FString 解引用得到 TCHAR*
			UE_LOG(LogTemp, Warning, TEXT("%s"), *Msg);
		}
	}
}
