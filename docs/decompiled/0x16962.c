// sub_16962 @ 0x16962 size 0x60
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_16962@<eax>(unsigned int a1@<esi>, int a2)
{
  int v2; // ecx
  int result; // eax

  sub_166EE(a1);
  *(_DWORD *)(a1 + 284) = 134152192;
  *(_DWORD *)(a1 + 64) = 134152192;
  *(_DWORD *)(a1 + 272) = 2;
  v2 = 1524456 * *(int *)((char *)&dword_6E0DC + a2);
  *(_DWORD *)(a1 + 72) = 134152192;
  *(_DWORD *)(a1 + 296) = v2;
  *(_DWORD *)(a1 + 120) = 2047;
  result = sub_162F9((float *)(a1 + 124), 4);
  *(_DWORD *)(a1 + 304) = &unk_480C0;
  *(_DWORD *)(a1 + 308) = &unk_480E0;
  return result;
}

