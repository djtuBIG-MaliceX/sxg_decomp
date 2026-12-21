// sub_13B0A @ 0x13b0a size 0x56
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL sub_13B0A()
{
  unsigned int v0; // kr00_4
  unsigned int v1; // kr04_4
  int v2; // eax
  int v9; // [esp+4h] [ebp-4h] BYREF

  if ( sub_1229C((WCHAR *)L"Software\\Microsoft\\DirectMusic", L"MMXDisabled", &v9) != 0 && v9 != 0 )
    return false;
  v0 = __readeflags();
  __writeeflags(v0 ^ 0x200000);
  v1 = __readeflags();
  v2 = v0 ^ v1;
  if ( v0 != v1 )
  {
    _EAX = 1;
    __asm { cpuid }
    return (_EDX & 0x800000) != 0;
  }
  return v2;
}

