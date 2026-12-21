// sub_27EF4 @ 0x27ef4 size 0x23
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
PVOID __stdcall sub_27EF4(void *a1)
{
  PVOID result; // eax

  result = a1;
  if ( a1 != nullptr )
    return ExAllocatePoolWithTag(PagedPool, ((unsigned int)a1 + 4095) & 0xFFFFF000, 0x206D6457u);
  return result;
}

