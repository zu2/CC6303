/*
 *	CC6303:  A C compiler for the 6803/6303 processors
 *	(C) 2019 Alan Cox
 *
 *	This compiler is built out of a much modified CC65 and all new code
 *	is placed under the same licence as the original. Please direct all
 *	cc6303 bugs to the author not to the cc65 developers unless you find
 *	a bug that is also present in cc65.
 */
/*****************************************************************************/
/*                                                                           */
/*                               assignment.c                                */
/*                                                                           */
/*                             Parse assignments                             */
/*                                                                           */
/*                                                                           */
/*                                                                           */
/* (C) 2002-2009, Ullrich von Bassewitz                                      */
/*                Roemerstrasse 52                                           */
/*                D-70794 Filderstadt                                        */
/* EMail:         uz@cc65.org                                                */
/*                                                                           */
/*                                                                           */
/* This software is provided 'as-is', without any expressed or implied       */
/* warranty.  In no event will the authors be held liable for any damages    */
/* arising from the use of this software.                                    */
/*                                                                           */
/* Permission is granted to anyone to use this software for any purpose,     */
/* including commercial applications, and to alter it and redistribute it    */
/* freely, subject to the following restrictions:                            */
/*                                                                           */
/* 1. The origin of this software must not be misrepresented; you must not   */
/*    claim that you wrote the original software. If you use this software   */
/*    in a product, an acknowledgment in the product documentation would be  */
/*    appreciated but is not required.                                       */
/* 2. Altered source versions must be plainly marked as such, and must not   */
/*    be misrepresented as being the original software.                      */
/* 3. This notice may not be removed or altered from any source              */
/*    distribution.                                                          */
/*                                                                           */
/*****************************************************************************/



/* cc65 */
#include "asmcode.h"
#include "assignment.h"
#include "codegen.h"
#include "datatype.h"
#include "error.h"
#include "expr.h"
#include "loadexpr.h"
#include "scanner.h"
#include "stackptr.h"
#include "stdnames.h"
#include "typecmp.h"
#include "typeconv.h"
#include "cpu.h"


/*****************************************************************************/
/*                                   Code                                    */
/*****************************************************************************/



void Assignment (ExprDesc* Expr)
/* Parse an assignment */
{
    ExprDesc Expr2;
    Type* ltype = Expr->Type;

    /* We must have an lvalue for an assignment */
    if (ED_IsRVal (Expr)) {
        Error ("Invalid lvalue in assignment");
    }

    /* Check for assignment to const */
    if (IsQualConst (ltype)) {
        Error ("Assignment to const");
    }

    /* Skip the '=' token */
    NextToken ();

    /* cc65 does not have full support for handling structs by value. Since
    ** assigning structs is one of the more useful operations from this
    ** family, allow it here.
    */
    if (IsClassStruct (ltype)) {

        /* Get the size of the left hand side. */
        unsigned Size = SizeOf (ltype);

        /* If the size is that of a basic type (char, int, long), we will copy
        ** the struct using the primary register, otherwise we use memcpy. In
        ** the former case, push the address only if really needed.
        */
        int UseReg = 1;
        Type* stype;
        switch (Size) {
            case SIZEOF_CHAR:   stype = type_uchar;             break;
            case SIZEOF_INT:    stype = type_uint;              break;
            case SIZEOF_LONG:   stype = type_ulong;             break;
            default:            stype = ltype; UseReg = 0;      break;
        }
        if (UseReg) {
            PushAddr (Expr);
        } else {
            LoadAddr (Expr);
            g_push (CF_PTR | CF_UNSIGNED, 0);
            g_statement();
        }

        /* Get the expression on the right of the '=' into the primary */
        hie1 (&Expr2);

        /* Check for equality of the structs */
        if (TypeCmp (ltype, Expr2.Type) < TC_STRICT_COMPATIBLE) {
            Error ("Incompatible types");
        }

        if (UseReg) {
            if (ED_IsLVal (&Expr2) || ED_IsIndirectRVal (&Expr2)) {
                Expr2.Type = stype;
                LoadExpr (CF_FORCECHAR, &Expr2);
            }
            Store (Expr, stype);
        } else if (ED_IsLVal (&Expr2) || ED_IsIndirectRVal (&Expr2)) {
            LoadAddr (&Expr2);
            g_push (CF_PTR | CF_UNSIGNED, 0);
            g_statement();
            g_push (CF_INT | CF_UNSIGNED | CF_CONST, CheckedSizeOf (ltype));
            g_call (CF_FIXARGC, Func_memcpy, 6);
            /* On 6800, memcpy drops its arguments. */
            if (CPU != CPU_6800)
                g_drop (6, 1);
            StackPtr += 6;

            /* memcpy returns the address of the result. */
            ED_MakeRValExpr (Expr);
            Expr->Flags |= E_RTYPE_INDIRECT;
            return;
        } else if (Size == 3) {
            g_putind (CF_STRUCT3, 0);
        } else {
            Error ("Structs of this size are not supported");
            pop (CF_PTR);
        }

    } else {

        /* Get the address on stack if needed */
        PushAddr (Expr);

        /* Read the expression on the right side of the '=' */
        hie1 (&Expr2);

        /* Do type conversion if necessary */
        TypeConversion (&Expr2, ltype);

        /* If necessary, load the value into the primary register */
        LoadExpr (CF_NONE, &Expr2);

        /* Generate a store instruction */
        Store (Expr, 0);

    }

    /* Preserve the field-width promotion before discarding field metadata. */
    if (ED_IsBitField (Expr) && Expr->BitWidth < INT_BITS) {
        Expr->Type = type_int;
    }
    /* Value is still in primary and not an lvalue */
    ED_MakeRValExpr (Expr);
}
