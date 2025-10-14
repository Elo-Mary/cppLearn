#define _CRT_SECURE_NO_WARNINGS 1

//C语言中的NULL是用宏实现的
//#ifndef NULL
//	#ifdef __cplusplus
//		#define NULL 0
//	#else
//		#define NULL ((void *)0)
//	#endif
//#endif
//既被当作0又被当成指针,有缺陷

//nullptr直接设置为关键字,是一种特殊类型的字面量，它可以转换成任意其他类型的指针类型

