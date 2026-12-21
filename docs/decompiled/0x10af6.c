// sub_10AF6 @ 0x10af6 size 0x183
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_10AF6(int this, unsigned int a2)
{
  unsigned int v2; // ebx
  _DWORD *v4; // edx
  unsigned int v5; // eax
  unsigned int v6; // edi
  char *v7; // eax
  char *v8; // eax
  _DWORD **v9; // ebx
  unsigned int i; // edi
  _DWORD *v11; // ecx
  struct _KMUTANT *Mutex; // [esp+8h] [ebp-8h]
  int v14; // [esp+Ch] [ebp-4h]
  _DWORD *v15; // [esp+18h] [ebp+8h]

  v14 = 0;
  v2 = a2;
  if ( a2 == 0 || a2 > 0x3E8 )
    return -2147024809;
  Mutex = (struct _KMUTANT *)(this + 428);
  sub_12274((PVOID)(this + 428));
  if ( *(_DWORD *)(this + 424) != a2 )
  {
    v4 = sub_10876(4 * a2, NonPagedPool, 0x50536D44u);
    v15 = v4;
    if ( v4 != nullptr )
    {
      if ( v2 != 0 )
        memset(v4, 0, 4 * v2);
      v5 = *(_DWORD *)(this + 424);
      if ( v5 >= v2 )
      {
        sub_109CA((_DWORD *)this);
        for ( i = 0; i < v2; ++i )
          v15[i] = *(_DWORD *)(*(_DWORD *)(this + 420) + 4 * i);
        while ( i < *(_DWORD *)(this + 424) )
        {
          v11 = *(_DWORD **)(*(_DWORD *)(this + 420) + 4 * i);
          if ( v11 != nullptr )
            ULI::`scalar deleting destructor'(v11, 1);
          ++i;
        }
      }
      else
      {
        v6 = 0;
        if ( v5 != 0 )
        {
          do
          {
            v4[v6] = *(_DWORD *)(*(_DWORD *)(this + 420) + 4 * v6);
            ++v6;
          }
          while ( v6 < *(_DWORD *)(this + 424) );
        }
        while ( v6 < v2 )
        {
          v7 = (char *)sub_10876(0xFE0u, NonPagedPool, 0x43536D44u);
          if ( v7 != nullptr )
            v8 = sub_107AE(v7);
          else
            v8 = nullptr;
          v15[v6] = v8;
          if ( v8 == nullptr )
            goto LABEL_22;
          v14 = sub_106AC(v8, this + 128, this);
          if ( v14 < 0 )
          {
            v9 = (_DWORD **)&v15[v6];
            if ( *v9 != nullptr )
              ULI::`scalar deleting destructor'(*v9, 1);
            *v9 = nullptr;
LABEL_22:
            v2 = v6;
            break;
          }
          sub_1074A((_DWORD *)v15[v6++], *(_DWORD *)(this + 88));
        }
      }
      if ( *(_DWORD *)(this + 420) != 0 )
        ExFreePool(*(PVOID *)(this + 420));
      *(_DWORD *)(this + 420) = v15;
      *(_DWORD *)(this + 424) = v2;
    }
    else
    {
      v14 = -2147024882;
    }
  }
  sub_12288(Mutex);
  return v14;
}

