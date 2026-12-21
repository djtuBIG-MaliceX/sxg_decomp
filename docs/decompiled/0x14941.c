// sub_14941 @ 0x14941 size 0x55
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_14941(DWORD a1, char a2, unsigned int a3, const void *a4)
{
  DWORD v4; // ecx
  struct _EXCEPTION_RECORD ExceptionRecord; // [esp+4h] [ebp-50h] BYREF

  ExceptionRecord.ExceptionRecord = nullptr;
  ExceptionRecord.ExceptionCode = a1;
  ExceptionRecord.ExceptionFlags = a2 & 1;
  ExceptionRecord.ExceptionAddress = sub_14941;
  if ( a4 != nullptr )
  {
    v4 = a3;
    if ( a3 > 0xF )
      v4 = 15;
    ExceptionRecord.NumberParameters = v4;
    if ( v4 != 0 )
      qmemcpy(ExceptionRecord.ExceptionInformation, a4, 4 * v4);
  }
  else
  {
    ExceptionRecord.NumberParameters = 0;
  }
  RtlRaiseException(&ExceptionRecord);
}

