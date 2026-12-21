// sub_3BA44 @ 0x3ba44 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void *__stdcall sub_3BA44(int a1)
{
  void *result; // eax

  result = sub_3B96F;
  if ( *(_BYTE *)(a1 + 313) != 2 )
    result = sub_34EBC;
  *(_DWORD *)(a1 + 284) = result;
  return result;
}

