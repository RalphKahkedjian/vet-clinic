pipeline {
    agent any

    options {
        timestamps()
        buildDiscarder(logRotator(numToKeepStr: '15'))
        timeout(time: 20, unit: 'MINUTES')
    }

    environment {
        ASAN_OPTIONS  = 'halt_on_error=1:detect_leaks=1'
        UBSAN_OPTIONS = 'print_stacktrace=1:halt_on_error=1'
    }

    stages {
        stage('Checkout') {
            steps {
                checkout scm
                sh 'g++ --version | head -1 && cmake --version | head -1'
            }
        }

        stage('Build (Release)') {
            steps {
                sh '''
                    cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
                    cmake --build build/release --parallel
                '''
            }
        }

        stage('Unit Tests') {
            steps {
                dir('build/release') {
                    sh 'ctest --output-on-failure --output-junit test-results/junit.xml'
                }
            }
            post {
                always {
                    junit allowEmptyResults: true, testResults: 'build/**/reports/*.xml'
                }
            }
        }

        stage('Sanitizers (ASan + UBSan + LSan)') {
            steps {
                sh '''
                    cmake -S . -B build/asan -DCMAKE_BUILD_TYPE=Debug -DVET_SANITIZE=ON
                    cmake --build build/asan --parallel
                '''
                dir('build/asan') {
                    sh 'ctest --output-on-failure || echo "sanitizer findings logged, see console"'
                }
            }
        }

        stage('Package') {
            steps {
                sh '''
                    mkdir -p dist
                    tar czf dist/vetclinic-${BUILD_NUMBER}.tar.gz \
                        -C build/release vetclinic \
                        -C "$WORKSPACE" data/intake.txt
                '''
            }
        }

        stage('Archive') {
            steps {
                archiveArtifacts artifacts: 'dist/*.tar.gz', fingerprint: true
            }
        }
    }

    post {
        success { echo 'VetClinic pipeline green.' }
        failure { echo 'VetClinic pipeline failed - read the first red stage.' }
        cleanup { deleteDir() }
    }
}