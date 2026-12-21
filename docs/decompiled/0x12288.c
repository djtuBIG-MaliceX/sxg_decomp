// sub_12288 @ 0x12288 size 0xf
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
LONG __stdcall sub_12288(PRKMUTEX Mutex)
{
  return KeReleaseMutex(Mutex, 0);
}

