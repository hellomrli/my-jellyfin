#include "ChromiumFlags.h"

#include <QProcess>
#include <QStringList>
#include <algorithm>

QString chromiumFlags(const QString& existing, const ChromiumFlagsOptions& options)
{
  const QStringList supplied = QProcess::splitCommand(existing);
  const auto hasSwitch = [&supplied](const QString& name) {
    return std::any_of(supplied.cbegin(), supplied.cend(), [&name](const QString& arg) {
      return arg == name || arg.startsWith(name + "=");
    });
  };

  QStringList added;
  if (!hasSwitch("--lang"))
    added << "--lang=zh-CN";

  const bool gpuDisabled = options.disableGpu || hasSwitch("--disable-gpu");
  if (options.disableGpu && !hasSwitch("--disable-gpu"))
    added << "--disable-gpu";

  if (!gpuDisabled)
  {
    if (options.disableGpuCompositing && !hasSwitch("--disable-gpu-compositing"))
      added << "--disable-gpu-compositing";

    const bool hasRasterSwitch = hasSwitch("--enable-gpu-rasterization")
                                 || hasSwitch("--disable-gpu-rasterization");
    if (!hasRasterSwitch)
    {
      if (options.gpuRasterization == "enabled")
        added << "--enable-gpu-rasterization";
      else if (options.gpuRasterization == "disabled")
        added << "--disable-gpu-rasterization";
    }
  }

  QStringList disabledFeatures;
  const QString featureSwitch = "--disable-features=";
  for (const QString& arg : supplied)
  {
    if (arg.startsWith(featureSwitch))
      disabledFeatures = arg.mid(featureSwitch.size()).split(',', Qt::SkipEmptyParts);
  }
  disabledFeatures << "MediaSessionService";
#ifdef Q_OS_LINUX
  // Native MPRIS owns the media keys instead of Chromium.
  disabledFeatures << "HardwareMediaKeyHandling";
#endif
  disabledFeatures.removeDuplicates();
  added << featureSwitch + disabledFeatures.join(',');

  if (options.disablePinch && !hasSwitch("--disable-pinch"))
    added << "--disable-pinch";
  if (options.ignoreCertificateErrors && !hasSwitch("--ignore-certificate-errors"))
    added << "--ignore-certificate-errors";

  if (options.jsHeapLimitMB > 0 && !hasSwitch("--js-flags"))
    added << QString("--js-flags=--max-old-space-size=%1").arg(options.jsHeapLimitMB);

  if (options.availablePointerTypes != 0 && options.primaryPointerType != 0
      && !hasSwitch("--blink-settings"))
  {
    added << QString("--blink-settings=primaryPointerType=%1,availablePointerTypes=%2")
               .arg(options.primaryPointerType)
               .arg(options.availablePointerTypes);
  }

  // Preserve quoting in user-supplied flags such as --js-flags="... ...".
  return existing.isEmpty() ? added.join(' ') : existing + ' ' + added.join(' ');
}
