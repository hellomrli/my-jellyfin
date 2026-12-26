#include <QtTest/QtTest>
#include <QProcess>
#include "utils/ChromiumFlags.h"

class TestChromiumFlags : public QObject
{
  Q_OBJECT

private slots:
  void defaults();
  void preservesUserFlags();
  void gpuOptions();
  void optionalFlags();
  void jsHeapAndPointerSettings();
};

void TestChromiumFlags::defaults()
{
  ChromiumFlagsOptions opts;
  const auto flags = chromiumFlags({}, opts);
  QVERIFY(flags.contains("--lang=zh-CN"));
  QVERIFY(!flags.contains("--enable-gpu-rasterization"));
  QVERIFY(!flags.contains("--disable-gpu-rasterization"));
  QVERIFY(!flags.contains("--disable-gpu-compositing"));
  QVERIFY(!flags.contains("--disable-gpu"));
  QVERIFY(flags.contains("MediaSessionService"));
  QVERIFY(!flags.contains("--ignore-certificate-errors"));
  QVERIFY(!flags.contains("--disable-pinch"));
  QVERIFY(!flags.contains("--js-flags"));
  QVERIFY(!flags.contains("--blink-settings"));
}

void TestChromiumFlags::preservesUserFlags()
{
  const QString supplied = "--lang=en-US --js-flags=\"--expose-gc --trace-gc\" --blink-settings=primaryPointerType=2 --disable-features=UserFeature";
  ChromiumFlagsOptions opts;
  opts.jsHeapLimitMB = 128;
  opts.primaryPointerType = 4;
  opts.availablePointerTypes = 4;
  const auto flags = chromiumFlags(supplied, opts);
  QVERIFY(flags.startsWith(supplied + " "));
  QVERIFY(!flags.contains("--lang=zh-CN"));
  QVERIFY(!flags.contains("--max-old-space-size"));
  QCOMPARE(flags.count("--blink-settings="), 1);
  const auto parsed = QProcess::splitCommand(flags);
  QVERIFY(parsed.contains("--js-flags=--expose-gc --trace-gc"));
  QVERIFY(parsed.last().contains("UserFeature,MediaSessionService"));
}

void TestChromiumFlags::gpuOptions()
{
  ChromiumFlagsOptions disabled;
  disabled.disableGpu = true;
  disabled.disableGpuCompositing = true;
  disabled.gpuRasterization = QStringLiteral("enabled");
  auto flags = chromiumFlags({}, disabled);
  QVERIFY(flags.contains("--disable-gpu"));
  QVERIFY(!flags.contains("--disable-gpu-compositing"));
  QVERIFY(!flags.contains("--enable-gpu-rasterization"));

  ChromiumFlagsOptions enabledRaster;
  enabledRaster.gpuRasterization = QStringLiteral("enabled");
  flags = chromiumFlags("--disable-gpu", enabledRaster);
  QCOMPARE(flags.count("--disable-gpu"), 1);
  QVERIFY(!flags.contains("--enable-gpu-rasterization"));

  flags = chromiumFlags({}, enabledRaster);
  QVERIFY(flags.contains("--enable-gpu-rasterization"));

  flags = chromiumFlags("--disable-gpu-rasterization", enabledRaster);
  QVERIFY(!flags.contains("--enable-gpu-rasterization"));

  ChromiumFlagsOptions disabledCompositingAndRaster;
  disabledCompositingAndRaster.disableGpuCompositing = true;
  disabledCompositingAndRaster.gpuRasterization = QStringLiteral("disabled");
  flags = chromiumFlags({}, disabledCompositingAndRaster);
  QVERIFY(flags.contains("--disable-gpu-compositing"));
  QVERIFY(flags.contains("--disable-gpu-rasterization"));
}

void TestChromiumFlags::optionalFlags()
{
  ChromiumFlagsOptions opts;
  opts.disablePinch = true;
  opts.ignoreCertificateErrors = true;
  const auto flags = chromiumFlags("--disable-pinch", opts);
  QCOMPARE(flags.count("--disable-pinch"), 1);
  QVERIFY(flags.contains("--ignore-certificate-errors"));
}

void TestChromiumFlags::jsHeapAndPointerSettings()
{
  ChromiumFlagsOptions opts;
  opts.jsHeapLimitMB = 128;
  opts.primaryPointerType = 4;
  opts.availablePointerTypes = 6;
  const auto flags = chromiumFlags({}, opts);
  QVERIFY(flags.contains("--js-flags=--max-old-space-size=128"));
  QVERIFY(flags.contains("--blink-settings=primaryPointerType=4,availablePointerTypes=6"));
}

QTEST_APPLESS_MAIN(TestChromiumFlags)
#include "test_chromiumflags.moc"
