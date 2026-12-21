// sub_34F77 @ 0x34f77 size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __usercall sub_34F77@<eax>(int a1@<esi>)
{
  *(_BYTE *)(a1 + 312) = *(_BYTE *)(a1 + 313);
  (*(void (__stdcall **)(int))(a1 + 284))(a1);
  return sub_3B168(a1);
}

