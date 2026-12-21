// sub_34F0B @ 0x34f0b size 0x22
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_34F0B(int a1, char a2)
{
  *(_BYTE *)(a1 + 312) = *(_BYTE *)(a1 + 313);
  *(_BYTE *)(a1 + 313) = a2;
  return (*(int (__stdcall **)(int))(a1 + 284))(a1);
}

