// swift-tools-version: 5.6
import PackageDescription

let package = Package(
    name: "QTABTest-iOS-Package",
    platforms: [.iOS(.v15)],
    products: [.library(name: "QTABTestSDK", targets: ["QTABTestLinkage"])],
    dependencies: [
        .package(
            url: "https://github.com/QuickTrackingSDK/QTCommon-iOS-Package.git",
            "1.10.6"..<"1.10.8"
        ),
    ],
    targets: [
        .binaryTarget(name: "QTABTestSDK", path: "Artifacts/QTABTestSDK.xcframework"),
        .target(
            name: "QTABTestLinkage",
            dependencies: [
                .product(name: "QTCommonSDK", package: "qtcommon-ios-package"),
                "QTABTestSDK",
            ]
        ),
    ]
)
