// sub_34F91 @ 0x34f91 size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34F91(int a1)
{
  int result; // eax
  char v2; // cl

  result = a1;
  v2 = *(_BYTE *)(a1 + 313);
  *(_BYTE *)(a1 + 305) = v2;
  if ( v2 == 18 )
    return (**(int (__stdcall ***)(int))(a1 + 268))(a1);
  *(_DWORD *)(a1 + 284) = sub_34EBC;
  return result;
}

