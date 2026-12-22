C********************************************************************
C NAME: <your name>
C ASGT: Activity 2 - Part 2 (Matrices)
C ORGN: CSUB - CMPS 3500
C FILE: matrixops.f
C DATE: <date>
C********************************************************************
C Reads:
C   m1.in as 6x5
C   m2.in as 5x6
C   m3.in as 5x5
C   v1.in as 5x1
C
C Performs (core examples you can expand to match your handout):
C   PROD66 = M1 * M2              (6x6)
C   PROD55 = M2 * M1              (5x5)
C   MV6    = M1 * V1              (6x1)
C   MV5    = M3 * V1              (5x1)
C   DOT    = V1 . MV5
C   M3T    = transpose(M3)        (5x5)
C   M3P    = power(M3, PWR)       (5x5)   (PWR read from stdin)
C
C Also implements:
C   TRANSPOSE55 : transpose of 5x5
C   POWER55     : A^N for any integer N >= 0 (identity for N=0)
C********************************************************************
      DOUBLE PRECISION DOT5
      EXTERNAL DOT5
      PROGRAM MATRIXOPS
      INTEGER I, J, PWR
      DOUBLE PRECISION M1(6,5), M2(5,6), M3(5,5), V1(5)
      DOUBLE PRECISION PROD66(6,6), PROD55(5,5)
      DOUBLE PRECISION MV6(6), MV5(5)
      DOUBLE PRECISION DOT
      DOUBLE PRECISION M3T(5,5), M3P(5,5)

C     ------------------ Read input files ---------------------------
      CALL READ_M1('m1.in', M1)
      CALL READ_M2('m2.in', M2)
      CALL READ_M3('m3.in', M3)
      CALL READ_V1('v1.in', V1)

C     ------------------ Operations --------------------------------
      CALL MATMUL_6x5_5x6(M1, M2, PROD66)
      CALL MATMUL_5x6_6x5(M2, M1, PROD55)

      CALL MATVEC_6x5(M1, V1, MV6)
      CALL MATVEC_5x5(M3, V1, MV5)

      DOT = DOT5(V1, MV5)

      CALL TRANSPOSE55(M3, M3T)

      WRITE(*,*) 'Enter integer power PWR for M3^PWR (>=0):'
      READ(*,*) PWR
      CALL POWER55(M3, PWR, M3P)

C     ------------------ Output ------------------------------------
      WRITE(*,*) '================= MATRIXOPS OUTPUT ================='
      WRITE(*,*) 'M1 (6x5):'
      CALL PRINT_6x5(M1)

      WRITE(*,*) 'M2 (5x6):'
      CALL PRINT_5x6(M2)

      WRITE(*,*) 'M3 (5x5):'
      CALL PRINT_5x5(M3)

      WRITE(*,*) 'V1 (5):'
      CALL PRINT_V5(V1)

      WRITE(*,*) 'PROD66 = M1*M2 (6x6):'
      CALL PRINT_6x6(PROD66)

      WRITE(*,*) 'PROD55 = M2*M1 (5x5):'
      CALL PRINT_5x5(PROD55)

      WRITE(*,*) 'MV6 = M1*V1 (6):'
      CALL PRINT_V6(MV6)

      WRITE(*,*) 'MV5 = M3*V1 (5):'
      CALL PRINT_V5(MV5)

      WRITE(*,*) 'DOT = V1 . (M3*V1) = ', DOT

      WRITE(*,*) 'M3T = transpose(M3) (5x5):'
      CALL PRINT_5x5(M3T)

      WRITE(*,*) 'M3P = M3^PWR, PWR = ', PWR
      CALL PRINT_5x5(M3P)

      WRITE(*,*) 'Done.'
      STOP
      END

C========================== FILE READERS ================================

      SUBROUTINE READ_M1(FNAME, A)
      CHARACTER*(*) FNAME
      DOUBLE PRECISION A(6,5)
      INTEGER U, I, J
      U = 10
      OPEN(UNIT=U, FILE=FNAME, STATUS='OLD', ERR=900)
      DO 20 I = 1, 6
         READ(U,*,END=901,ERR=901) (A(I,J), J=1,5)
   20 CONTINUE
      CLOSE(U)
      RETURN
  900 WRITE(*,*) 'ERROR: cannot open ', FNAME
      STOP
  901 WRITE(*,*) 'ERROR: bad/short data in ', FNAME
      STOP
      END

      SUBROUTINE READ_M2(FNAME, A)
      CHARACTER*(*) FNAME
      DOUBLE PRECISION A(5,6)
      INTEGER U, I, J
      U = 11
      OPEN(UNIT=U, FILE=FNAME, STATUS='OLD', ERR=900)
      DO 20 I = 1, 5
         READ(U,*,END=901,ERR=901) (A(I,J), J=1,6)
   20 CONTINUE
      CLOSE(U)
      RETURN
  900 WRITE(*,*) 'ERROR: cannot open ', FNAME
      STOP
  901 WRITE(*,*) 'ERROR: bad/short data in ', FNAME
      STOP
      END

      SUBROUTINE READ_M3(FNAME, A)
      CHARACTER*(*) FNAME
      DOUBLE PRECISION A(5,5)
      INTEGER U, I, J
      U = 12
      OPEN(UNIT=U, FILE=FNAME, STATUS='OLD', ERR=900)
      DO 20 I = 1, 5
         READ(U,*,END=901,ERR=901) (A(I,J), J=1,5)
   20 CONTINUE
      CLOSE(U)
      RETURN
  900 WRITE(*,*) 'ERROR: cannot open ', FNAME
      STOP
  901 WRITE(*,*) 'ERROR: bad/short data in ', FNAME
      STOP
      END

      SUBROUTINE READ_V1(FNAME, V)
      CHARACTER*(*) FNAME
      DOUBLE PRECISION V(5)
      INTEGER U, I
      U = 13
      OPEN(UNIT=U, FILE=FNAME, STATUS='OLD', ERR=900)
      DO 10 I = 1, 5
         READ(U,*,END=901,ERR=901) V(I)
   10 CONTINUE
      CLOSE(U)
      RETURN
  900 WRITE(*,*) 'ERROR: cannot open ', FNAME
      STOP
  901 WRITE(*,*) 'ERROR: bad/short data in ', FNAME
      STOP
      END

C========================== MULTIPLY KERNELS ============================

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

      SUBROUTINE MATMUL_5x5(A, B, C)
      DOUBLE PRECISION A(5,5), B(5,5), C(5,5)
      INTEGER I, J, K
      DO 30 I = 1, 5
         DO 20 J = 1, 5
            C(I,J) = 0.0D0
            DO 10 K = 1, 5
               C(I,J) = C(I,J) + A(I,K) * B(K,J)
   10       CONTINUE
   20    CONTINUE
   30 CONTINUE
      RETURN
      END

      SUBROUTINE MATVEC_6x5(A, X, Y)
      DOUBLE PRECISION A(6,5), X(5), Y(6)
      INTEGER I, K
      DO 20 I = 1, 6
         Y(I) = 0.0D0
         DO 10 K = 1, 5
            Y(I) = Y(I) + A(I,K) * X(K)
   10    CONTINUE
   20 CONTINUE
      RETURN
      END

      SUBROUTINE MATVEC_5x5(A, X, Y)
      DOUBLE PRECISION A(5,5), X(5), Y(5)
      INTEGER I, K
      DO 20 I = 1, 5
         Y(I) = 0.0D0
         DO 10 K = 1, 5
            Y(I) = Y(I) + A(I,K) * X(K)
   10    CONTINUE
   20 CONTINUE
      RETURN
      END

      DOUBLE PRECISION FUNCTION DOT5(X, Y)
      DOUBLE PRECISION X(5), Y(5)
      INTEGER I
      DOT5 = 0.0D0
      DO 10 I = 1, 5
         DOT5 = DOT5 + X(I) * Y(I)
   10 CONTINUE
      RETURN
      END

C========================== REQUIRED FUNCTIONS ===========================

C transpose for 5x5 matrix: AT = transpose(A)
      SUBROUTINE TRANSPOSE55(A, AT)
      DOUBLE PRECISION A(5,5), AT(5,5)
      INTEGER I, J
      DO 20 I = 1, 5
         DO 10 J = 1, 5
            AT(J,I) = A(I,J)
   10    CONTINUE
   20 CONTINUE
      RETURN
      END

C power for 5x5 matrix: AP = A^N for integer N >= 0
      SUBROUTINE POWER55(A, N, AP)
      DOUBLE PRECISION A(5,5), AP(5,5)
      DOUBLE PRECISION BASE(5,5), TEMP(5,5)
      INTEGER N, I, J

      IF (N .LT. 0) THEN
         WRITE(*,*) 'ERROR: POWER55 only supports N >= 0'
         STOP
      ENDIF

C     AP = Identity
      DO 20 I = 1, 5
         DO 10 J = 1, 5
            AP(I,J) = 0.0D0
            BASE(I,J) = A(I,J)
   10    CONTINUE
         AP(I,I) = 1.0D0
   20 CONTINUE

      IF (N .EQ. 0) RETURN

C     Repeated multiplication (simple + clear)
      DO 50 I = 2, N
         CALL MATMUL_5x5(AP, A, TEMP)
         CALL COPY55(TEMP, AP)
   50 CONTINUE

      IF (N .EQ. 1) THEN
         CALL COPY55(A, AP)
      ENDIF

      RETURN
      END

      SUBROUTINE COPY55(SRC, DST)
      DOUBLE PRECISION SRC(5,5), DST(5,5)
      INTEGER I, J
      DO 20 I = 1, 5
         DO 10 J = 1, 5
            DST(I,J) = SRC(I,J)
   10    CONTINUE
   20 CONTINUE
      RETURN
      END

C========================== PRINT HELPERS ================================

      SUBROUTINE PRINT_6x5(A)
      DOUBLE PRECISION A(6,5)
      INTEGER I, J
 1000 FORMAT(5(1X,1PE12.4))
      DO 10 I = 1, 6
         WRITE(*,1000) (A(I,J), J=1,5)
   10 CONTINUE
      RETURN
      END

      SUBROUTINE PRINT_5x6(A)
      DOUBLE PRECISION A(5,6)
      INTEGER I, J
 1001 FORMAT(6(1X,1PE12.4))
      DO 10 I = 1, 5
         WRITE(*,1001) (A(I,J), J=1,6)
   10 CONTINUE
      RETURN
      END

      SUBROUTINE PRINT_6x6(A)
      DOUBLE PRECISION A(6,6)
      INTEGER I, J
 1002 FORMAT(6(1X,1PE12.4))
      DO 10 I = 1, 6
         WRITE(*,1002) (A(I,J), J=1,6)
   10 CONTINUE
      RETURN
      END

      SUBROUTINE PRINT_5x5(A)
      DOUBLE PRECISION A(5,5)
      INTEGER I, J
 1003 FORMAT(5(1X,1PE12.4))
      DO 10 I = 1, 5
         WRITE(*,1003) (A(I,J), J=1,5)
   10 CONTINUE
      RETURN
      END

      SUBROUTINE PRINT_V5(V)
      DOUBLE PRECISION V(5)
      INTEGER I
 1004 FORMAT(1X,1PE12.4)
      DO 10 I = 1, 5
         WRITE(*,1004) V(I)
   10 CONTINUE
      RETURN
      END

      SUBROUTINE PRINT_V6(V)
      DOUBLE PRECISION V(6)
      INTEGER I
 1005 FORMAT(1X,1PE12.4)
      DO 10 I = 1, 6
         WRITE(*,1005) V(I)
   10 CONTINUE
      RETURN
      END
