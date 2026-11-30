# Quick Tracking iOS A/B 实验 Swift Package

本仓库提供 Quick Tracking A/B 实验 SDK，最低支持 iOS 15.0。SwiftPM 产品和 Swift 模块均为 `QTABTestSDK`。 [1.4.6 标签](https://github.com/QuickTrackingSDK/QTABTest-iOS-Package/tree/1.4.6)

## 在 Xcode 接入

1. 请 Quick Tracking 对接人为接入使用的 GitHub 账号开通本仓库和 `QTCommon-iOS-Package` 的 **Read** 权限。用该账号接受邀请，并在开发机配置 GitHub SSH 密钥。若组织要求 SSO，请为该密钥授权。 [GitHub SSH 配置](https://docs.github.com/en/authentication/connecting-to-github-with-ssh/adding-a-new-ssh-key-to-your-github-account)
2. 在 **File → Add Package Dependencies…** 中添加 `ssh://git@github.com/QuickTrackingSDK/QTABTest-iOS-Package.git`，选择 **Exact Version** `1.4.6`，并将 `QTABTestSDK` 产品添加到 App target。
3. 用同样方式添加 `ssh://git@github.com/QuickTrackingSDK/QTCommon-iOS-Package.git`，将 `QTCommonSDK` 产品添加到 App target，版本选 **Exact Version** `1.10.6` 或 `1.10.7`。ABTest 包允许解析 `1.10.6..<1.10.8`，两个产品共用同一份 QTCommon。 [QTCommon 接入说明](https://github.com/QuickTrackingSDK/QTCommon-iOS-Package)
4. 在该 App target 的 **Build Settings → Other Linker Flags** 中保留 `$(inherited)` 和已有参数，为所用构建配置添加 `-ObjC`，以链接 SDK 的 Objective-C 分类。

## 在 Swift 中初始化

应用确认用户已同意隐私协议后，先设置 QTCommon 收数域名并同步初始化 QTCommon，再启动 A/B 实验 SDK。`experimentURL` 使用 Quick Tracking 为 App 提供的完整实验分流 URL。 [A/B 实验 iOS SDK 接入说明](https://help.aliyun.com/zh/document_detail/2865413.html)

同时使用 APM 时，把 APM 配置放在这次 QTCommon 初始化之前，初始化返回后再启动 A/B 实验。 [APM 接入说明](https://github.com/QuickTrackingSDK/QTAPM-iOS-Package)

```swift
import QTCommon
import QTABTestSDK

func startABTest(
    hasPrivacyConsent: Bool,
    appKey: String,
    primaryDomain: String,
    experimentURL: String
) {
    guard hasPrivacyConsent else { return }
    QTConfigure.setCustomDomain(primaryDomain, standbyDomain: "")
    QTConfigure.initWithAppkey(appKey, channel: "App Store")
    let options = QTABTestConfigOptions(url: experimentURL)
    QTABTest.start(with: options)
}
```
