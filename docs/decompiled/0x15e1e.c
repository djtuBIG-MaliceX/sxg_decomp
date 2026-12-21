// RtlRaiseException @ 0x15e1e size 0x6
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
// attributes: thunk
void __stdcall RtlRaiseException(PEXCEPTION_RECORD ExceptionRecord)
{
  __imp_RtlRaiseException(ExceptionRecord);
}

