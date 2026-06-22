project(
  'ring_demo',
  'c',
  version: '0.1',
  default_options: [
    'c_std=c2x',
    'warning_level=3',
  ],
)

threads_dep = dependency('threads')

inc = include_directories('include')

sources = files('src/main.c', 'src/message.c', 'src/ring.c', 'src/pool.c')

executable('ring_demo', sources, include_directories: inc, dependencies: threads_dep)
