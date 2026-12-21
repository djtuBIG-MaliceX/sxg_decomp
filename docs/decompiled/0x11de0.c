// sub_11DE0 @ 0x11de0 size 0x23c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_11DE0(int this, int ***a2, PRKMUTEX Mutex, int a4, unsigned int *P, int a6)
{
  struct _KMUTANT *v6; // edi
  int **v7; // eax
  int **v8; // esi
  unsigned int *v9; // ebx
  struct _LIST_ENTRY *v10; // eax
  _DWORD *v11; // eax
  int *v12; // edi
  int *i; // edx
  struct _LIST_ENTRY *v14; // eax
  _DWORD *v15; // eax
  unsigned int *p_Abandoned; // edi
  unsigned int *v17; // edi
  int *j; // eax
  int *v19; // eax
  int *k; // eax
  LONG *v21; // eax
  unsigned int v23; // [esp-Ch] [ebp-1Ch]
  int v24; // [esp-8h] [ebp-18h]
  int v26; // [esp+Ch] [ebp-4h]

  v6 = (struct _KMUTANT *)this;
  v26 = -2147467259;
  v7 = (int **)sub_12230(0xCu);
  if ( v7 != nullptr )
  {
    *v7 = nullptr;
    v7[1] = nullptr;
    v7[2] = nullptr;
    v8 = v7;
  }
  else
  {
    v8 = nullptr;
  }
  if ( v8 != nullptr )
  {
    v9 = P;
    v8[2] = (int *)*P;
    v26 = 0;
    P = (unsigned int *)v9[1];
    v10 = (struct _LIST_ENTRY *)P;
    v9[1] = 0;
    if ( v10 != nullptr )
    {
      while ( v10 < Mutex->Header.WaitListHead.Flink )
      {
        v11 = (_DWORD *)sub_12230(0x30u);
        if ( v11 != nullptr )
          v12 = (int *)sub_11D40(v11);
        else
          v12 = nullptr;
        if ( v12 == nullptr )
          goto LABEL_39;
        v24 = a6;
        *v12 = (int)v8[1];
        v8[1] = v12;
        if ( sub_11C2A((int)v12, (int)Mutex, a4, &P, *(_DWORD *)(this + 252), v24) < 0 )
          return v26;
        sub_12274((PVOID)(this + 256));
        for ( i = *(int **)(this + 4 * (v12[7] % 0x1Fu) + 124); i != nullptr; i = (int *)*i )
        {
          if ( v12[7] == i[6] )
          {
            v12[1] = (int)i;
            ++*((_WORD *)i + 14);
            sub_114AA(v12 + 1);
            break;
          }
        }
        sub_12288((PRKMUTEX)(this + 256));
        v10 = (struct _LIST_ENTRY *)P;
        if ( P == nullptr )
        {
          v6 = (struct _KMUTANT *)this;
          goto LABEL_20;
        }
      }
      v26 = -2005397209;
      goto LABEL_49;
    }
LABEL_20:
    v14 = (struct _LIST_ENTRY *)v9[2];
    if ( v14 != nullptr )
    {
      if ( v14 >= Mutex->Header.WaitListHead.Flink )
      {
        v26 = -2005397210;
LABEL_49:
        ULI::`scalar deleting destructor'(v8, 1);
        return v26;
      }
      v15 = (_DWORD *)sub_12230(0x60u);
      if ( v15 != nullptr )
        P = (unsigned int *)sub_11B90(v15);
      else
        P = nullptr;
      if ( P == nullptr )
      {
LABEL_39:
        v26 = -2147024882;
        goto LABEL_49;
      }
      p_Abandoned = (unsigned int *)&v6[7].Abandoned;
      sub_11358(P, *p_Abandoned);
      v23 = *p_Abandoned;
      v17 = P;
      v26 = sub_1168A(P, (int)Mutex, a4, v9[2], v23, a6);
      if ( v26 < 0 )
      {
        ExFreePool(v17);
        goto LABEL_49;
      }
      for ( j = v8[1]; j != nullptr; j = (int *)*j )
      {
        if ( j[9] == 0 )
        {
          j[9] = (int)v17;
          ++*((_WORD *)v17 + 46);
        }
      }
      if ( *((_WORD *)v17 + 46) == 0 )
        ExFreePool(v17);
      v6 = (struct _KMUTANT *)this;
    }
    else
    {
      for ( k = v8[1]; k != nullptr; k = (int *)*k )
      {
        if ( k[9] == 0 )
        {
          v26 = -2005397207;
          goto LABEL_49;
        }
      }
    }
    sub_12274(&v6[8]);
    v19 = v8[2];
    if ( (v9[5] & 1) != 0 )
    {
      *v8 = nullptr;
      sub_11086(&v6->Header.LockNV + (unsigned int)v19 % 0x1F, v8);
    }
    else
    {
      v21 = &v6->Header.LockNV + (unsigned int)v19 % 0x1F;
      *v8 = (int *)*v21;
      *v21 = (LONG)v8;
    }
    sub_12288(v6 + 8);
    *a2 = v8;
  }
  return v26;
}

