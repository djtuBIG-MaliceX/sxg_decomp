// sub_3DA1B @ 0x3da1b size 0x28
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3DA1B(int a1)
{
  int result; // eax

  if ( byte_CF243 != 0 )
  {
    result = a1;
    if ( *(_BYTE *)(a1 + 330) <= 1u )
    {
      nullsub_8();
      sub_39AC6();
      return sub_2FB29();
    }
  }
  return result;
}

