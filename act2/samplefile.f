C NAME: <you name here>
C ASGT: Activity 2 - Part 2 (Matrices)
C ORGN: CSUB - CMPS 3500
C FILE: samplefile.f   (Copy/rename to matrixops.f)
C DATE: <date here>
C********************************************************************
C This starter is intentionally "classic" FORTRAN 77:
C   - fixed-form layout
C   - explicit array sizes (no dynamic allocation)
C   - subroutines for the main kernels
C
C You must:
C   1) Read input files:
C        m1.in as 6x5
C        m2.in as 5x6
C        m3.in as 5x5
C        v1.in as 5x1 (vector length 5)
C   2) Perform the required operations from the lab handout.
C   3) Add the pipeline diagnostics + verification harness:
C        - trace( m1*m2 ) == trace( m2*m1 )   (within tolerance)
C        - transpose(m1*m2) == transpose(m2)*transpose(m1) (within tolerance)
C        - report: trace, Frobenius norm, maxabs for prod1 and prod2
C        - write a short summary report to matrix_report.out
C********************************************************************

      PROGRAM MATRIXOPS
      INTEGER I,J
      DOUBLE PRECISION M1(6,5), M2(5,6), M3(5,5)
      DOUBLE PRECISION V1(5)
      DOUBLE PRECISION PROD1(6,6), PROD2(5,5)
      DOUBLE PRECISION TPROD1(6,6), RHS66(6,6)
      DOUBLE PRECISION M2T65(6,5), M1T56(5,6)
      DOUBLE PRECISION TR1, TR2, FN1, FN2, MX1, MX2
      DOUBLE PRECISION EPS
      PARAMETER (EPS = 1.0D-9)

      CALL READ_M1('m1.in', M1)
      CALL READ_M2('m2.in', M2)
      CALL READ_M3('m3.in', M3)
      CALL READ_V1('v1.in', V1)

C     Required products (these two are also used by the invariants)
      CALL MATMUL_6x5_5x6(M1, M2, PROD1)
      CALL MATMUL_5x6_6x5(M2, M1, PROD2)

C     ------------------------------------------------------------
C     Pipeline diagnostics (report-style output)
C     ------------------------------------------------------------
      TR1 = TRACE66(PROD1)
      TR2 = TRACE55(PROD2)

      FN1 = FROB66(PROD1)
      FN2 = FROB55(PROD2)

      MX1 = MAXABS66(PROD1)
      MX2 = MAXABS55(PROD2)

      CALL WRITE_REPORT('matrix_report.out', TR1, TR2, FN1, FN2, MX1, MX2)

C     ------------------------------------------------------------
C     Verification harness (PASS/FAIL with tolerances)
C     ------------------------------------------------------------
      CALL CHECK_TRACE_INVARIANT(TR1, TR2)

      CALL TRANSPOSE66(PROD1, TPROD1)
      CALL TRANSPOSE_M2(M2, M2T65)
      CALL TRANSPOSE_M1(M1, M1T56)
      CALL MATMUL_6x5_5x6(M2T65, M1T56, RHS66)
      CALL CHECK_MAT66_CLOSE(TPROD1, RHS66, 1.0D-7)

C     Build the second invariant:
C       transpose(m1*m2)  ==  transpose(m2) * transpose(m1)
      CALL TRANSPOSE66(PROD1, TPROD1)
      C     Build the second invariant:
C       transpose(m1*m2)  ==  transpose(m2) * transpose(m1)
C
C     You will implement this once you have TRANSPOSE_M1 working.
C     Suggested steps:
C       1) CALL TRANSPOSE66(PROD1, TPROD1)
C       2) CALL TRANSPOSE_M2(M2, M2T65)        ! 6x5
C       3) CALL TRANSPOSE_M1(M1, M1T56)        ! 5x6
C       4) CALL MATMUL_6x5_5x6(M2T65, M1T56, RHS66)
C       5) CALL CHECK_MAT66_CLOSE(TPROD1, RHS66, 1.0D-7)
C
C     (Placeholders declared below; the program will still compile/run
C      even before you complete the check.)

      WRITE(*,*) 'Done (see matrix_report.out and PASS/FAIL checks).'
      STOP
      END

C========================== FILE READERS ================================

      SUBROUTINE READ_M1(FNAME, A)
      CHARACTER*(*) FNAME
      DOUBLE PRECISION A(6,5)
      INTEGER U, I, J
      U = 10
      OPEN(UNIT=U, FILE=FNAME, STATUS='OLD')
      DO 20 I = 1, 6
         READ(U,*) (A(I,J), J=1,5)
   20 CONTINUE
      CLOSE(U)
      RETURN
      END

      SUBROUTINE READ_M2(FNAME, A)
      CHARACTER*(*) FNAME
      DOUBLE PRECISION A(5,6)
      INTEGER U, I, J
      U = 11
      OPEN(UNIT=U, FILE=FNAME, STATUS='OLD')
      DO 20 I = 1, 5
         READ(U,*) (A(I,J), J=1,6)
   20 CONTINUE
      CLOSE(U)
      RETURN
      END

      SUBROUTINE READ_M3(FNAME, A)
      CHARACTER*(*) FNAME
      DOUBLE PRECISION A(5,5)
      INTEGER U, I, J
      U = 12
      OPEN(UNIT=U, FILE=FNAME, STATUS='OLD')
      DO 20 I = 1, 5
         READ(U,*) (A(I,J), J=1,5)
   20 CONTINUE
      CLOSE(U)
      RETURN
      END

      SUBROUTINE READ_V1(FNAME, V)
      CHARACTER*(*) FNAME
      DOUBLE PRECISION V(5)
      INTEGER U, I
      U = 13
      OPEN(UNIT=U, FILE=FNAME, STATUS='OLD')
      DO 10 I = 1, 5
         READ(U,*) V(I)
   10 CONTINUE
      CLOSE(U)
      RETURN
      END

C========================== KERNELS =====================================

      SUBROUTINE MATMUL_6x5_5x6(A, B, C)
      DOUBLE PRECISION A(6,5), B(5,6), C(6,6)
      INTEGER I, J, K
      DO 30 I = 1, 6
         DO 20 J = 1, 6
            C(I,J) = 0.0D0
            DO 10 K = 1, 5
               C(I,J) = C(I,J) + A(I,K) * B(K,J)
   10       CONTINUE
   20    CONTINUE
   30 CONTINUE
      RETURN
      END

      SUBROUTINE MATMUL_5x6_6x5(A, B, C)
      DOUBLE PRECISION A(5,6), B(6,5), C(5,5)
      INTEGER I, J, K
      DO 30 I = 1, 5
         DO 20 J = 1, 5
            C(I,J) = 0.0D0
            DO 10 K = 1, 6
               C(I,J) = C(I,J) + A(I,K) * B(K,J)
   10       CONTINUE
   20    CONTINUE
   30 CONTINUE
      RETURN
      END

      SUBROUTINE TRANSPOSE66(A, AT)
      DOUBLE PRECISION A(6,6), AT(6,6)
      INTEGER I, J
      DO 20 I = 1, 6
         DO 10 J = 1, 6
            AT(J,I) = A(I,J)
   10    CONTINUE
   20 CONTINUE
      RETURN
      END

C Transpose of m2 (5x6) -> m2T (6x5)
      SUBROUTINE TRANSPOSE_M2(M2, M2T)
      DOUBLE PRECISION M2(5,6), M2T(6,5)
      INTEGER I,J
      DO 40 I = 1, 5
         DO 35 J = 1, 6
            M2T(J,I) = M2(I,J)
   35    CONTINUE
   40 CONTINUE
      RETURN
      END

C TODO (students): implement TRANSPOSE_M1: m1(6x5) -> m1T(5x6)

C========================== DIAGNOSTICS =================================

      DOUBLE PRECISION FUNCTION TRACE66(A)
      DOUBLE PRECISION A(6,6)
      INTEGER I
      TRACE66 = 0.0D0
      DO 10 I = 1, 6
         TRACE66 = TRACE66 + A(I,I)
   10 CONTINUE
      RETURN
      END

      DOUBLE PRECISION FUNCTION TRACE55(A)
      DOUBLE PRECISION A(5,5)
      INTEGER I
      TRACE55 = 0.0D0
      DO 10 I = 1, 5
         TRACE55 = TRACE55 + A(I,I)
   10 CONTINUE
      RETURN
      END

      DOUBLE PRECISION FUNCTION FROB66(A)
      DOUBLE PRECISION A(6,6)
      INTEGER I,J
      FROB66 = 0.0D0
      DO 20 I = 1, 6
         DO 10 J = 1, 6
            FROB66 = FROB66 + A(I,J) * A(I,J)
   10    CONTINUE
   20 CONTINUE
      FROB66 = DSQRT(FROB66)
      RETURN
      END

      DOUBLE PRECISION FUNCTION FROB55(A)
      DOUBLE PRECISION A(5,5)
      INTEGER I,J
      FROB55 = 0.0D0
      DO 20 I = 1, 5
         DO 10 J = 1, 5
            FROB55 = FROB55 + A(I,J) * A(I,J)
   10    CONTINUE
   20 CONTINUE
      FROB55 = DSQRT(FROB55)
      RETURN
      END

      DOUBLE PRECISION FUNCTION MAXABS66(A)
      DOUBLE PRECISION A(6,6)
      INTEGER I,J
      DOUBLE PRECISION T
      MAXABS66 = 0.0D0
      DO 20 I = 1, 6
         DO 10 J = 1, 6
            T = DABS(A(I,J))
            IF (T .GT. MAXABS66) MAXABS66 = T
   10    CONTINUE
   20 CONTINUE
      RETURN
      END

      DOUBLE PRECISION FUNCTION MAXABS55(A)
      DOUBLE PRECISION A(5,5)
      INTEGER I,J
      DOUBLE PRECISION T
      MAXABS55 = 0.0D0
      DO 20 I = 1, 5
         DO 10 J = 1, 5
            T = DABS(A(I,J))
            IF (T .GT. MAXABS55) MAXABS55 = T
   10    CONTINUE
   20 CONTINUE
      RETURN
      END

      SUBROUTINE WRITE_REPORT(FNAME, TR1, TR2, FN1, FN2, MX1, MX2)
      CHARACTER*(*) FNAME
      DOUBLE PRECISION TR1, TR2, FN1, FN2, MX1, MX2
      INTEGER U
      U = 20
      OPEN(UNIT=U, FILE=FNAME, STATUS='UNKNOWN')
  100 FORMAT(A)
  110 FORMAT(A,1X,F14.6)
  120 FORMAT(A,1X,1PE14.6)
      WRITE(U,100) 'MatrixOps Pipeline Report'
      WRITE(U,100) '========================='
      WRITE(U,110) 'trace(prod1=m1*m2) =', TR1
      WRITE(U,110) 'trace(prod2=m2*m1) =', TR2
      WRITE(U,110) 'frob(prod1)        =', FN1
      WRITE(U,110) 'frob(prod2)        =', FN2
      WRITE(U,120) 'maxabs(prod1)      =', MX1
      WRITE(U,120) 'maxabs(prod2)      =', MX2
      CLOSE(U)
      RETURN
      END

C========================== VERIFICATION =================================

      SUBROUTINE CHECK_TRACE_INVARIANT(TR1, TR2)
      DOUBLE PRECISION TR1, TR2, DIFF
      DOUBLE PRECISION TOL
      PARAMETER (TOL = 1.0D-7)
      DIFF = DABS(TR1 - TR2)
      IF (DIFF .LE. TOL) THEN
         WRITE(*,*) 'PASS: trace(m1*m2) == trace(m2*m1)  diff=', DIFF
      ELSE
         WRITE(*,*) 'FAIL: trace(m1*m2) != trace(m2*m1)  diff=', DIFF
      ENDIF
      RETURN
      END


      SUBROUTINE TRANSPOSE_M1(M1, M1T)
      DOUBLE PRECISION M1(6,5), M1T(5,6)
      INTEGER I,J
C     TODO: implement m1T(J,I) = m1(I,J)
      DO 20 I = 1, 6
         DO 10 J = 1, 5
            M1T(J,I) = M1(I,J)
   10    CONTINUE
   20 CONTINUE
      RETURN
      END

      SUBROUTINE CHECK_MAT66_CLOSE(A, B, TOL)
      DOUBLE PRECISION A(6,6), B(6,6), TOL
      INTEGER I,J
      DOUBLE PRECISION D, MAXD
      MAXD = 0.0D0
      DO 20 I = 1, 6
         DO 10 J = 1, 6
            D = DABS(A(I,J) - B(I,J))
            IF (D .GT. MAXD) MAXD = D
   10    CONTINUE
   20 CONTINUE
      IF (MAXD .LE. TOL) THEN
         WRITE(*,*) 'PASS: transpose(m1*m2) == t(m2)*t(m1)  maxdiff=', MAXD
      ELSE
         WRITE(*,*) 'FAIL: transpose(m1*m2) != t(m2)*t(m1)  maxdiff=', MAXD
      ENDIF
      RETURN
      END