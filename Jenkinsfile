pipeline {
  agent {
    label 'cpp-linux'
  }

  options {
    timestamps()
    timeout(time: 30, unit: 'MINUTES')
    buildDiscarder(logRotator(numToKeepStr: '10'))
  }

  triggers {
    pollSCM('H/2 * * * *')
  }

  environment {
    ARTIFACTORY_URL  = 'http://artifactory:8082'
    ARTIFACTORY_REPO = 'bazel-devops-releases'
    BUILD_NAME       = 'bazel-devops-lab'
  }

  stages {
    stage('Environment & Toolchain Check') {
      steps {
        sh '''
          g++ --version
          bazel --version
          cmake --version
          ninja --version
          jf --version
        '''
      }
    }

    stage('Bazel 9 Build & Unit Tests') {
      steps {
        sh '''
          bazel build //...
          bazel test --test_output=errors //...
        '''
      }
    }

    stage('CMake + Ninja Build & CTest') {
      steps {
        sh '''
          cmake -S . -B build-cmake -G Ninja -DCMAKE_BUILD_TYPE=Release
          cmake --build build-cmake -j"$(nproc)"
          ctest --test-dir build-cmake --output-on-failure
        '''
      }
    }

    stage('Sanitizer Quality Gate (ASan + UBSan)') {
      steps {
        sh '''
          bazel test \
            --cxxopt="-fsanitize=address,undefined" \
            --cxxopt="-fno-omit-frame-pointer" \
            --linkopt="-fsanitize=address,undefined" \
            --test_output=errors \
            //...
        '''
      }
    }

    stage('Package Release Artifact') {
      steps {
        sh '''
          rm -rf dist
          mkdir -p dist/bin dist/cmake-bin
          find -L bazel-bin -type f -executable ! -name "*.so*" ! -name "*.a" ! -name "*.params" ! -name "*.repo_mapping" ! -path "*runfiles*" ! -path "*_objs*" -exec cp {} dist/bin/ \\; || true
          find build-cmake -maxdepth 1 -type f -executable -exec cp {} dist/cmake-bin/ \\; || true

          SHORT_SHA=$(git rev-parse --short HEAD)
          ARCHIVE="bazel-devops-lab-${BUILD_NUMBER}-${SHORT_SHA}.tar.gz"
          tar -czf "${ARCHIVE}" -C dist bin cmake-bin
          sha256sum "${ARCHIVE}" > "${ARCHIVE}.sha256"
          echo "${ARCHIVE}" > .artifact_name
        '''
      }
    }

    stage('Publish to JFrog Artifactory') {
      steps {
        withCredentials([usernamePassword(
          credentialsId: 'artifactory-creds',
          usernameVariable: 'JF_USER',
          passwordVariable: 'JF_PASS'
        )]) {
          sh '''
            ARCHIVE=$(cat .artifact_name)
            jf c add local-artifactory \
              --url="${ARTIFACTORY_URL}" \
              --user="${JF_USER}" \
              --password="${JF_PASS}" \
              --interactive=false \
              --overwrite=true

            jf rt upload "${ARCHIVE}" "${ARTIFACTORY_REPO}/bazel-devops-lab/${BUILD_NUMBER}/" \
              --build-name="${BUILD_NAME}" \
              --build-number="${BUILD_NUMBER}" \
              --flat=true

            jf rt build-collect-env "${BUILD_NAME}" "${BUILD_NUMBER}"
            jf rt build-add-git "${BUILD_NAME}" "${BUILD_NUMBER}"
            jf rt build-publish "${BUILD_NAME}" "${BUILD_NUMBER}"
          '''
        }
      }
    }
  }

  post {
    always {
      archiveArtifacts artifacts: '*.tar.gz,*.sha256', allowEmptyArchive: true
    }
  }
}
