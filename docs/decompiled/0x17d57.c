// sub_17D57 @ 0x17d57 size 0x44
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __userpurge sub_17D57@<eax>(int a1@<eax>, int a2@<ecx>, int a3, int a4)
{
  int v5; // edi
  int v6; // esi

  v5 = sub_17BD9(a1, *(int *)((char *)&dword_6E0D8 + a2));
  sub_173B3(7, 0, 1);
  v6 = (*(int (__stdcall **)(int, int, int, _DWORD))((char *)&dword_6E100 + a2))(
         a3,
         a4,
         v5,
         *(int *)((char *)&dword_6E0E8 + a2));
  sub_173B3(7, v5, 0);
  return v6;
}

